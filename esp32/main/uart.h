#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(void);
void uart_send(const char *data);
void uart_send_bytes(const uint8_t *data, int len);
int uart_recv(uint8_t *buf, int len, int timeout_ms);

#endif