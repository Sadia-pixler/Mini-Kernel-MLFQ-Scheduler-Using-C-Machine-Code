#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"

#define MAX_QUEUES 3
#define TIME_SLICE_HIGH 1
#define TIME_SLICE_MEDIUM 2
#define TIME_SLICE_LOW 3
#define VGA_WIDTH 80

typedef struct queue {
    process_t* procs[MAX_PROCESSES];
    int count;
} queue_t;

extern queue_t mlfq[MAX_QUEUES];
extern int current_pid;

void scheduler_add_process(process_t* p);
int scheduler_tick(void);
void scheduler_print_header(void);
void scheduler_print_queues(void);  // Single dynamic queue map

#endif

