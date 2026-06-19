#include "boot_jump.h"
#include "flash_if.h"

#define SRAM_START      0x20000000
#define SRAM_END        0x20005000

typedef void (*pFunction)(void);

uint8_t Boot_CheckAppValid(uint32_t app_addr)
{
    uint32_t app_stack;
    uint32_t app_reset;

    app_stack = *(volatile uint32_t*)app_addr;
    app_reset = *(volatile uint32_t*)(app_addr + 4);

    if ((app_stack < SRAM_START) || (app_stack > SRAM_END))
    {
        return 0;
    }

    if ((app_reset < app_addr) || (app_reset > FLASH_END_ADDR))
    {
        return 0;
    }

    return 1;
}

void Boot_JumpToApp(uint32_t app_addr)
{
    uint32_t app_stack;
    uint32_t app_reset;
    pFunction app_entry;

    app_stack = *(volatile uint32_t*)app_addr;
    app_reset = *(volatile uint32_t*)(app_addr + 4);

    app_entry = (pFunction)app_reset;

    __disable_irq();

    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    SCB->VTOR = app_addr;

    __set_MSP(app_stack);

    app_entry();
}
