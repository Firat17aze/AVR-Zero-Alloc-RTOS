#include <avr/io.h>
#include <math.h>
#include "scheduler.h"
#include "uart.h"

volatile uint32_t idle_ticks = 0;
volatile uint32_t total_ticks = 0;

void task_led1(void) {
    PORTB ^= (1 << PB0);
}

void task_led2(void) {
    PORTB ^= (1 << PB1);
}

void task_stress(void) {
    for (uint8_t i = 0; i < 100; i++) {
        volatile float x = sqrt(i * 3.14);
        (void)x;
    }
}

void task_monitor(void) {
    uint32_t load = 0;
    
    if (total_ticks > 0) {
        uint32_t busy_ticks = total_ticks - idle_ticks;
        load = (busy_ticks * 100) / total_ticks;
    }
    
    uart_print("CPU Load: ");
    uart_print_int(load);
    uart_print(" %\r\n");
    
    idle_ticks = 0;
    total_ticks = 0;
}

int main(void) {
    DDRB |= (1 << PB0) | (1 << PB1);
    PORTB &= ~((1 << PB0) | (1 << PB1));
    
    uart_init(9600);
    scheduler_init();
    scheduler_add_task(task_led1, 1000);
    scheduler_add_task(task_led2, 100);
    scheduler_add_task(task_stress, 50);
    scheduler_add_task(task_monitor, 1000);
    
    while (1) {
        total_ticks++;
        if (!scheduler_update()) {
            idle_ticks++;
        }
    }
    
    return 0;
}
