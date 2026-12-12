#ifndef PROCESS_H
#define PROCESS_H

#define MAX_PROCESSES 3

typedef enum {
    PROC_READY,
    PROC_RUNNING,
    PROC_DONE
} proc_state_t;

typedef struct process {
    int pid;
    int queue_level;       // 0 = High, 1 = Medium, 2 = Low
    int total_runtime;     // Remaining execution time
    int time_slice;        // Remaining time slice
    int wait_time;         // ⭐ REQUIRED for promotion (aging)
    proc_state_t state;
} process_t;

typedef void (*process_func_t)(void);

extern process_t process_table[MAX_PROCESSES];
extern process_func_t process_functions[MAX_PROCESSES];

void process_create(int pid);

#endif

