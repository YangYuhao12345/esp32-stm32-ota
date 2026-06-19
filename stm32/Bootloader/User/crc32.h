#ifndef __CRC32_H
#define __CRC32_H

#include "stm32f10x.h"                  // Device header

#define CRC32_INIT_VALUE  0xFFFFFFFF

uint32_t CRC32_UpdateByte(uint32_t crc, uint8_t data);
uint32_t CRC32_UpdateBuffer(uint32_t crc, uint8_t *buf, uint32_t len);
uint32_t CRC32_Final(uint32_t crc);

uint32_t CRC32_CalcFlash(uint32_t addr, uint32_t len);

#endif
