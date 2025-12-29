#include "uart.h"
#include <avr/io.h>

void uart_init(uint32_t baud_rate) {
    uint16_t ubrr = (F_CPU / (16UL * baud_rate)) - 1;
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr);
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_tx_byte(uint8_t data) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

void uart_print(const char* str) {
    while (*str) {
        uart_tx_byte(*str++);
    }
}

void uart_print_int(uint32_t num) {
    char buffer[11];
    uint8_t idx = 0;
    
    if (num == 0) {
        uart_tx_byte('0');
        return;
    }
    
    while (num > 0 && idx < 10) {
        buffer[idx++] = '0' + (num % 10);
        num /= 10;
    }
    
    while (idx > 0) {
        uart_tx_byte(buffer[--idx]);
    }
}
