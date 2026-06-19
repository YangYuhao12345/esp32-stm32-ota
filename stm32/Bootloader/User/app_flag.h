#ifndef __APP_FLAG_H
#define __APP_FLAG_H

#include "stm32f10x.h"                  // Device header

#define APP_FLAG_A     0xA5A5
#define APP_FLAG_B     0x5A5A
#define APP_FLAG_EMPTY 0xFFFF

uint8_t AppFlag_Get(void);
uint8_t AppFlag_SetActive(uint32_t app_addr);
uint8_t AppFlag_Clear(void);

#endif
