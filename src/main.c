#include <avr/io.h>
#include "scheduler.h"
#include "uart.h"

#define MAX_IDLE 1000

volatile uint32_t idle_ticks = 0;

void task_led1(void) {
    PORTB ^= (1 << PB0);
}

void task_led2(void) {
    PORTB ^= (1 << PB1);
}

void task_monitor(void) {
    uint32_t load;
    
    if (idle_ticks > MAX_IDLE) {
        load = 0;
    } else {
        load = 100 - ((idle_ticks * 100) / MAX_IDLE);
    }
    
    uart_print("CPU Load: ");
    uart_print_int(load);
    uart_print(" %\r\n");
    
    idle_ticks = 0;
}

int main(void) {
    DDRB |= (1 << PB0) | (1 << PB1);
    PORTB &= ~((1 << PB0) | (1 << PB1));
    
    uart_init(9600);
    scheduler_init();
    scheduler_add_task(task_led1, 1000);
    scheduler_add_task(task_led2, 100);
    scheduler_add_task(task_monitor, 1000);
    
    while (1) {
        if (!scheduler_update()) {
            idle_ticks++;
        }
    }
    
    return 0;
}
