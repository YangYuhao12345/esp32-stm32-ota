#include "uart.h"
#include "driver/uart.h"
#include <string.h>

#define UART_NUM UART_NUM_1
#define TXD_PIN 17
#define RXD_PIN 18

void uart_init(void)
{
    uart_config_t cfg = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };

    uart_driver_install(UART_NUM, 2048, 2048, 0, NULL, 0);
    uart_param_config(UART_NUM, &cfg);
    uart_set_pin(UART_NUM, TXD_PIN, RXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
}

void uart_send(const char *data)
{
    uart_write_bytes(UART_NUM, data, strlen(data));
}

void uart_send_bytes(const uint8_t *data, int len)
{
    uart_write_bytes(UART_NUM, (const char *)data, len);
}

int uart_recv(uint8_t *buf, int len, int timeout_ms)
{
    return uart_read_bytes(UART_NUM, buf, len, pdMS_TO_TICKS(timeout_ms));
}