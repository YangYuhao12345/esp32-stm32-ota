#include "ota_system.h"
#include "uart.h"
#include "ota_sender.h"
#include "ota_state.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define OTA_PACKET_SIZE          64
#define OTA_ACK_TIMEOUT_TICKS    300

static ota_state_t state;

static uint32_t size = 1380;
static uint32_t crc  = 0;

static uint8_t bin[1380];
static uint32_t offset = 0;

static uint32_t timeout = 0;

static char rxbuf[128];
static char rx_line[128];
static int rx_line_len = 0;

static volatile int stm32_wait_flag = 0;
static volatile int ack_start_flag  = 0;
static volatile int ready_data_flag = 0;
static volatile int ack_data_flag   = 0;
static volatile int ack_end_flag    = 0;

static uint32_t ota_crc32_calc(const uint8_t *data, uint32_t len)
{
    uint32_t crc_val = 0xFFFFFFFF;

    for (uint32_t i = 0; i < len; i++)
    {
        crc_val ^= data[i];

        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc_val & 0x00000001)
            {
                crc_val = (crc_val >> 1) ^ 0xEDB88320;
            }
            else
            {
                crc_val >>= 1;
            }
        }
    }

    return crc_val ^ 0xFFFFFFFF;
}

static void ota_uart_handle_line(const char *line)
{
    if (line == NULL)
    {
        return;
    }

    if (strstr(line, "WAIT OTA_START") != NULL)
    {
        stm32_wait_flag = 1;
        return;
    }

    if (strcmp(line, "ACK_START") == 0)
    {
        ack_start_flag = 1;
        return;
    }

    if (strcmp(line, "READY_DATA") == 0)
    {
        ready_data_flag = 1;
        return;
    }

    if (strcmp(line, "ACK_DATA") == 0)
    {
        ack_data_flag = 1;
        return;
    }

    if (strcmp(line, "ACK_END") == 0)
    {
        ack_end_flag = 1;
        return;
    }

    if (strstr(line, "CRC OK") != NULL)
    {
        ack_end_flag = 1;
        return;
    }

    if (strstr(line, "CRC FAIL") != NULL)
    {
        state = OTA_ERROR;
        return;
    }
}

static void ota_uart_rx_process(const uint8_t *buf, int len)
{
    for (int i = 0; i < len; i++)
    {
        char ch = (char)buf[i];

        if (ch == '\r')
        {
            continue;
        }

        if (ch == '\n')
        {
            rx_line[rx_line_len] = '\0';

            if (rx_line_len > 0)
            {
                printf("RX LINE: %s\n", rx_line);
                ota_uart_handle_line(rx_line);
            }

            rx_line_len = 0;
            continue;
        }

        if (rx_line_len < (int)sizeof(rx_line) - 1)
        {
            rx_line[rx_line_len++] = ch;
        }
        else
        {
            rx_line_len = 0;
        }
    }
}

void ota_system_init(void)
{
    uart_init();

    state = OTA_WAIT_STM32_READY;

    offset = 0;
    timeout = 0;
    rx_line_len = 0;

    stm32_wait_flag = 0;
    ack_start_flag = 0;
    ready_data_flag = 0;
    ack_data_flag = 0;
    ack_end_flag = 0;

    memset(bin, 0xAA, sizeof(bin));
    memset(rxbuf, 0, sizeof(rxbuf));
    memset(rx_line, 0, sizeof(rx_line));

    crc = ota_crc32_calc(bin, size);

    printf("BIN SIZE: %lu\r\n", size);
    printf("BIN CRC : 0x%08lX\r\n", crc);
}

void ota_system_run(void)
{
    int len;

    len = uart_recv((uint8_t *)rxbuf, sizeof(rxbuf) - 1, 10);

    if (len > 0)
    {
        rxbuf[len] = '\0';
        printf("RX: %s\r\n", rxbuf);
        ota_uart_rx_process((uint8_t *)rxbuf, len);
    }

    switch (state)
    {
        case OTA_WAIT_STM32_READY:
            if (stm32_wait_flag)
            {
                printf("STM32 READY, SEND START\r\n");

                stm32_wait_flag = 0;
                timeout = 0;

                state = OTA_SEND_START;
            }
            else
            {
                timeout++;

                if (timeout > OTA_ACK_TIMEOUT_TICKS)
                {
                    printf("WAIT STM32 READY...\r\n");
                    timeout = 0;
                }
            }
            break;

        case OTA_SEND_START:
            timeout = 0;

            ack_start_flag = 0;
            ready_data_flag = 0;
            ack_data_flag = 0;
            ack_end_flag = 0;

            ota_start(size, crc);

            state = OTA_WAIT_START_ACK;
            break;

        case OTA_WAIT_START_ACK:
            if (ack_start_flag && ready_data_flag)
            {
                printf("START OK, READY DATA OK\r\n");

                ack_start_flag = 0;
                ready_data_flag = 0;

                offset = 0;
                timeout = 0;

                state = OTA_SEND_DATA;
            }
            else
            {
                timeout++;

                if (timeout > OTA_ACK_TIMEOUT_TICKS)
                {
                    printf("START/READY timeout, stop ota\r\n");
                    state = OTA_ERROR;
                    timeout = 0;
                }
            }
            break;

        case OTA_SEND_DATA:
            if (offset >= size)
            {
                state = OTA_FINISH;
                break;
            }

            ack_data_flag = 0;
            timeout = 0;

            ota_send_packet(bin, offset, size);

            state = OTA_WAIT_DATA_ACK;
            break;

        case OTA_WAIT_DATA_ACK:
            if (ack_data_flag)
            {
                uint32_t sent_len;

                sent_len = (size - offset > OTA_PACKET_SIZE) ?
                           OTA_PACKET_SIZE :
                           (size - offset);

                offset += sent_len;

                ack_data_flag = 0;
                timeout = 0;

                if (offset >= size)
                {
                    state = OTA_FINISH;
                }
                else
                {
                    state = OTA_SEND_DATA;
                }
            }
            else
            {
                timeout++;

                if (timeout > OTA_ACK_TIMEOUT_TICKS)
                {
                    printf("DATA ACK timeout -> resend\r\n");

                    ack_data_flag = 0;
                    timeout = 0;

                    state = OTA_SEND_DATA;
                }
            }
            break;

        case OTA_FINISH:
            printf("OTA DONE, wait STM32 CRC result...\r\n");

            if (ack_end_flag)
            {
                printf("STM32 OTA SUCCESS\r\n");
                state = OTA_ERROR;
            }
            break;

        case OTA_ERROR:
            break;

        default:
            break;
    }
}