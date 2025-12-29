#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(uint32_t baud_rate);
void uart_print(const char* str);
void uart_print_int(uint32_t num);
void uart_tx_byte(uint8_t data);

#endif
