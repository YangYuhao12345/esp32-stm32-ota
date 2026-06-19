#include "ota_sender.h"
#include "uart.h"

#include <stdio.h>
#include <stdint.h>

void ota_start(uint32_t size, uint32_t crc)
{
    char buf[64];

    sprintf(buf, "OTA_START,%lu,%08lX\r\n", size, crc);
    uart_send(buf);

    printf("Send: %s", buf);
}

void ota_send_packet(uint8_t *bin, uint32_t offset, uint32_t size)
{
    uint32_t len;

    if (offset >= size)
    {
        return;
    }

    len = (size - offset > 64) ? 64 : (size - offset);

    if (offset == 0)
    {
        printf("ESP32 FIRST PACKET: ");

        for (int i = 0; i < 16; i++)
        {
            printf("%02X ", bin[i]);
        }

        printf("\r\n");
    }

    uart_send_bytes(&bin[offset], len);

    printf("Send packet: %lu/%lu\r\n", offset + len, size);
}