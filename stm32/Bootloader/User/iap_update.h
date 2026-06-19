#ifndef __IAP_UPDATE_H
#define __IAP_UPDATE_H

#include "stm32f10x.h"                  // Device header


#define IAP_PACKET_SIZE    64

uint8_t IAP_UpdateApp(uint32_t app_addr, uint32_t firmware_size);

#endif
