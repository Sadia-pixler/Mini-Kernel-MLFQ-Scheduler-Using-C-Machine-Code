#include "timer.h"
#include "io.h"
#include "process.h"
#include "scheduler.h"

void kmain() {
    clear_screen();  // wipe bootloader output

    // ===== STATIC BANNER (never overwritten) =====
    print_at("KERNEL STARTED", 0);
    print_at("Simple OS Kernel - MLFQ Scheduler Demo", 1);
    print_at("====================================", 2);
    print_at("MLFQ: High / Medium / Low Queues", 3);

    // Create processes
    process_create(0);
    process_create(1);
    process_create(2);

    // Add to scheduler
    scheduler_add_process(&process_table[0]);
    scheduler_add_process(&process_table[1]);
    scheduler_add_process(&process_table[2]);

    // Print static table header ONCE
    scheduler_print_header();

    // Run exactly 16 ticks (0..15)
    for (int i = 0; i < 16; i++) {
        int pid = scheduler_tick(); // Tick updates table and process states
        if (pid == -1) break;       // All processes completed

        // crude delay for QEMU visibility
        for (volatile int d = 0; d < 1500000; d++);
    }

    print_at("[Kernel] All processes completed.", 25);
    while(1); // halt
}

