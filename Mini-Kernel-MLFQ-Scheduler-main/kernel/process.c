#include "process.h"
#include "scheduler.h"

// Global process table
process_t process_table[MAX_PROCESSES];

// Create a process and initialize its state
void process_create(int pid) {
    process_t *p = &process_table[pid];
    p->pid = pid;
    p->queue_level = 0;               // start in High queue
    p->total_runtime = 5;            // total ticks for completion
    p->time_slice = TIME_SLICE_HIGH;  // initial slice
    p->state = PROC_READY;
}

// Example process functions (empty, behavior is shown via table)
void process_P0(void) {}
void process_P1(void) {}
void process_P2(void) {}
