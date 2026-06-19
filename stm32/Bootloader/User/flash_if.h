#ifndef __FLASH_IF_H
#define __FLASH_IF_H

#include "stm32f10x.h"                  // Device header

#define FLASH_PAGE_SIZE        1024

#define BOOT_ADDR              0x08000000
#define BOOT_SIZE              0x00004000

#define APP_A_ADDR             0x08004000
#define APP_A_SIZE             0x00004000
#define APP_A_END_ADDR         0x08007FFF

#define APP_B_ADDR             0x08008000
#define APP_B_SIZE             0x00004000
#define APP_B_END_ADDR         0x0800BFFF

#define APP_FLAG_ADDR          0x0800F800
#define FLASH_PARAM_ADDR       0x0800F800

#define FLASH_END_ADDR         0x0800FFFF

uint8_t Flash_ErasePage(uint32_t page_addr);
uint8_t Flash_WriteHalfWord(uint32_t addr, uint16_t data);
uint8_t Flash_WriteData(uint32_t addr, uint8_t *data, uint32_t len);
uint8_t Flash_ReadData(uint32_t addr, uint8_t *data, uint32_t len);

#endif
