#ifndef __OTA_PROTOCOL_H
#define __OTA_PROTOCOL_H

#include "stm32f10x.h"                  // Device header

uint8_t OTA_WaitStartCommand(uint32_t *firmware_size, uint32_t *firmware_crc);

#endif
