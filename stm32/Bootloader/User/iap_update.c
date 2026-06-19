#include "iap_update.h"
#include "flash_if.h"
#include "usart.h"
#include "crc32.h"
#include <stdio.h>

static uint32_t IAP_GetAppMaxSize(uint32_t app_addr)
{
    if (app_addr == APP_A_ADDR)
        return APP_A_SIZE;
    else if (app_addr == APP_B_ADDR)
        return APP_B_SIZE;

    return 0;
}

static uint8_t IAP_EraseAppArea(uint32_t app_addr, uint32_t firmware_size)
{
    uint32_t addr;
    uint32_t app_end;
    uint32_t max_size;

    if (firmware_size == 0)
        return 0;

    max_size = IAP_GetAppMaxSize(app_addr);
    if (max_size == 0)
        return 0;

    if (firmware_size > max_size)
        return 0;

    app_end = app_addr + max_size;

    for (addr = app_addr; addr < app_end; addr += FLASH_PAGE_SIZE)
    {
        if (Flash_ErasePage(addr) == 0)
            return 0;
    }

    return 1;
}

uint8_t IAP_UpdateApp(uint32_t app_addr, uint32_t firmware_size)
{
    uint8_t buf[IAP_PACKET_SIZE];
    uint32_t received_size = 0;
    uint32_t write_addr = app_addr;
    uint32_t current_len;
    uint32_t i;
    char ch;

    uint32_t retry = 0;
    uint32_t rx_crc = CRC32_INIT_VALUE;

    USART1_SendString("IAP START\r\n");

    USART1_SendString("WRITE BASE: ");
    USART1_SendHex32(write_addr);
    USART1_SendString("\r\n");

    if (IAP_EraseAppArea(app_addr, firmware_size) == 0)
    {
        USART1_SendString("ERASE APP FAIL\r\n");
        return 0;
    }

    USART1_SendString("ERASE APP OK\r\n");

    USART1_FlushRx();
    USART1_SendString("READY_DATA\r\n");
    USART1_WaitTxComplete();

    while (received_size < firmware_size)
    {
        current_len = firmware_size - received_size;

        if (current_len > IAP_PACKET_SIZE)
            current_len = IAP_PACKET_SIZE;

        USART1_SendString("WAIT PACKET\r\n");

        for (i = 0; i < current_len; i++)
        {
            retry = 0;

            while (USART1_GetCharTimeout(&ch, 100000) == 0)
            {
                retry++;

                if (retry > 1000)
                {
                    USART1_SendString("RECV TIMEOUT\r\n");
                    USART1_WaitTxComplete();
                    return 0;
                }
            }

            buf[i] = (uint8_t)ch;
        }

        if (received_size == 0)
        {
            USART1_SendString("FIRST PACKET: ");

            for (i = 0; i < 16; i++)
            {
                USART1_SendHex8(buf[i]);
                USART1_SendString(" ");
            }

            USART1_SendString("\r\n");
        }

        rx_crc = CRC32_UpdateBuffer(rx_crc, buf, current_len);

        if (Flash_WriteData(write_addr, buf, current_len) == 0)
        {
            USART1_SendString("WRITE APP FAIL\r\n");

            USART1_SendString("WRITE ADDR: ");
            USART1_SendHex32(write_addr);
            USART1_SendString("\r\n");

            return 0;
        }

        USART1_SendString("WRITE PACKET OK\r\n");

        write_addr += current_len;
        received_size += current_len;

        USART1_SendString("ACK_DATA\r\n");
        USART1_WaitTxComplete();
    }

    USART1_SendString("RX CRC: ");
    USART1_SendHex32(CRC32_Final(rx_crc));
    USART1_SendString("\r\n");

    USART1_SendString("IAP FINISH\r\n");
    USART1_WaitTxComplete();

    return 1;
}
