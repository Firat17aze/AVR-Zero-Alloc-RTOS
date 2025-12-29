#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

#define MAX_TASKS 8

typedef void (*task_func_t)(void);

typedef struct {
    task_func_t func;
    uint16_t interval;
    uint16_t last_run;
} task_t;

void scheduler_init(void);
uint8_t scheduler_add_task(task_func_t func, uint16_t interval);
uint8_t scheduler_update(void);
uint16_t scheduler_get_tick(void);

#endif
