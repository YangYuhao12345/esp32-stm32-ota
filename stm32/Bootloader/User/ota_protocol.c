#include "ota_protocol.h"
#include "usart.h"
#include <string.h>
#include <stdlib.h>

#define OTA_CMD_BUF_SIZE 64

static uint32_t HexStringToUint32(const char *str)
{
    uint32_t value = 0;
    char ch;

    while (*str)
    {
        ch = *str++;

        if (ch >= '0' && ch <= '9')
        {
            value = (value << 4) + (ch - '0');
        }
        else if (ch >= 'A' && ch <= 'F')
        {
            value = (value << 4) + (ch - 'A' + 10);
        }
        else if (ch >= 'a' && ch <= 'f')
        {
            value = (value << 4) + (ch - 'a' + 10);
        }
        else
        {
            break;
        }
    }

    return value;
}

uint8_t OTA_WaitStartCommand(uint32_t *firmware_size, uint32_t *firmware_crc)
{
    char buf[OTA_CMD_BUF_SIZE];
    uint8_t index = 0;
    char ch;
    uint32_t timeout = 3000;
    char *p_size;
    char *p_crc;

    memset(buf, 0, sizeof(buf));

    while (timeout--)
    {
        if (USART1_GetCharTimeout(&ch, 10000))
        {
            if ((ch == '\r') || (ch == '\n'))
            {
                buf[index] = '\0';

                if (strncmp(buf, "OTA_START,", 10) == 0)
                {
                    p_size = buf + 10;
                    p_crc = strchr(p_size, ',');

                    if (p_crc != 0)
                    {
                        *p_crc = '\0';
                        p_crc++;

                        *firmware_size = (uint32_t)atoi(p_size);
                        *firmware_crc = HexStringToUint32(p_crc);

                        if ((*firmware_size > 0) && (*firmware_crc != 0))
                        {
                            return 1;
                        }
                    }
                }

                index = 0;
                memset(buf, 0, sizeof(buf));
            }
            else
            {
                if (index < OTA_CMD_BUF_SIZE - 1)
                {
                    buf[index++] = ch;
                    buf[index] = '\0';
                }
                else
                {
                    index = 0;
                    memset(buf, 0, sizeof(buf));
                }
            }
        }
    }

    return 0;
}
