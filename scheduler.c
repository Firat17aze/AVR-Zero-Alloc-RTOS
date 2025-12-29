#include "scheduler.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static task_t task_pool[MAX_TASKS];
static uint8_t task_count = 0;
volatile uint16_t system_tick = 0;

void scheduler_init(void) {
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS10) | (1 << CS11);
    OCR1A = 249;
    TIMSK1 = (1 << OCIE1A);
    sei();
}

ISR(TIMER1_COMPA_vect) {
    system_tick++;
}

uint8_t scheduler_add_task(task_func_t func, uint16_t interval) {
    if (task_count >= MAX_TASKS) {
        return 0;
    }
    
    task_pool[task_count].func = func;
    task_pool[task_count].interval = interval;
    task_pool[task_count].last_run = 0;
    task_count++;
    
    return 1;
}

uint8_t scheduler_update(void) {
    uint16_t current_tick = system_tick;
    uint8_t tasks_ran = 0;
    
    for (uint8_t i = 0; i < task_count; i++) {
        uint16_t elapsed = current_tick - task_pool[i].last_run;
        
        if (elapsed >= task_pool[i].interval) {
            task_pool[i].func();
            task_pool[i].last_run = current_tick;
            tasks_ran = 1;
        }
    }
    
    return tasks_ran;
}

uint16_t scheduler_get_tick(void) {
    return system_tick;
}
