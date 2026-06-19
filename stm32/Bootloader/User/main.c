#include "stm32f10x.h"                  // Device header
#include "usart.h"
#include "led.h"
#include "boot_jump.h"
#include "ota_protocol.h"
#include "iap_update.h"
#include "flash_if.h"
#include "crc32.h"
#include "app_flag.h"
#include "boot_config.h"
#include "parser.h"

typedef enum
{
    BOOT_WAIT_CMD,
    BOOT_RECEIVE,
    BOOT_VERIFY,
    BOOT_SET_FLAG,
    BOOT_JUMP_APP,
    BOOT_ERROR
}boot_state_t;

static boot_state_t g_boot_state = BOOT_WAIT_CMD;

int main(void)
{
    uint32_t firmware_size = 0;
    uint32_t firmware_crc = 0;
    uint32_t calc_crc = 0;

    uint32_t active_addr = 0;
    uint32_t upgrade_addr = 0;

    LED_Init();
    USART1_Init();

    LED_BlinkTimes(3);

    USART1_SendString("BOOTLOADER START\r\n");

    while (1)
    {
        switch (g_boot_state)
        {
            case BOOT_WAIT_CMD:
            {
                USART1_SendString("WAIT OTA_START...\r\n");

                if (OTA_WaitStartCommand(&firmware_size, &firmware_crc))
                {
                    USART1_SendString("ACK_START\r\n");

                    active_addr = Boot_GetActiveApp();

                    if (active_addr == APP_A_ADDR)
                        upgrade_addr = APP_B_ADDR;
                    else
                        upgrade_addr = APP_A_ADDR;

                    g_boot_state = BOOT_RECEIVE;
                }
                break;
            }

            case BOOT_RECEIVE:
            {
                if (IAP_UpdateApp(upgrade_addr, firmware_size))
                {
                    g_boot_state = BOOT_VERIFY;
                }
                else
                {
                    g_boot_state = BOOT_ERROR;
                }
                break;
            }

            case BOOT_VERIFY:
            {
                calc_crc = CRC32_CalcFlash(upgrade_addr, firmware_size);

                if (calc_crc == firmware_crc)
                {
                    g_boot_state = BOOT_SET_FLAG;
                }
                else
                {
                    USART1_SendString("CRC FAIL\r\n");
                    g_boot_state = BOOT_ERROR;
                }
                break;
            }

            case BOOT_SET_FLAG:
            {
                if (AppFlag_SetActive(upgrade_addr))
                {
                    USART1_SendString("APP FLAG OK\r\n");
                    USART1_SendString("ACK_END\r\n");
                    USART1_WaitTxComplete();

                    g_boot_state = BOOT_JUMP_APP;
                }
                else
                {
                    USART1_SendString("APP FLAG FAIL\r\n");
                    g_boot_state = BOOT_ERROR;
                }
                break;
            }

            case BOOT_JUMP_APP:
            {
                active_addr = Boot_GetActiveApp();

                if (Boot_CheckAppValid(active_addr))
                {
                    Boot_JumpToApp(active_addr);
                }

                g_boot_state = BOOT_ERROR;
                break;
            }

            case BOOT_ERROR:
            default:
            {
                LED_FastBlinkLoop();
                break;
            }
        }
    }
}
