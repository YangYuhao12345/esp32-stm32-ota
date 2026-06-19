#ifndef OTA_SENDER_H
#define OTA_SENDER_H

#include <stdint.h>

void ota_start(uint32_t size, uint32_t crc);
void ota_send_packet(uint8_t *bin, uint32_t offset, uint32_t size);

#endif