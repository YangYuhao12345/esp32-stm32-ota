#include "flash_if.h"
#include "app_flag.h"

uint32_t Boot_GetActiveApp(void)
{
    uint16_t flag = *(volatile uint16_t*)APP_FLAG_ADDR;

    if (flag == APP_FLAG_B)
        return APP_B_ADDR;

    return APP_A_ADDR;
}
