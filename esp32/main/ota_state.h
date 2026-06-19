#ifndef OTA_STATE_H
#define OTA_STATE_H

typedef enum
{
    OTA_WAIT_STM32_READY = 0,
    OTA_SEND_START,
    OTA_WAIT_START_ACK,
    OTA_SEND_DATA,
    OTA_WAIT_DATA_ACK,
    OTA_FINISH,
    OTA_ERROR
} ota_state_t;

#endif