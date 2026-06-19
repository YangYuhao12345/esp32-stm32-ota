#ifndef __BOOT_JUMP_H
#define __BOOT_JUMP_H

#include "stm32f10x.h"

#define APP_ADDR        0x08004000

uint8_t Boot_CheckAppValid(uint32_t app_addr);
void Boot_JumpToApp(uint32_t app_addr);

#endif
