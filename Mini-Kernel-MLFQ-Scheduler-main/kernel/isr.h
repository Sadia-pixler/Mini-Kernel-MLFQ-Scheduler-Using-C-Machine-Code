#ifndef ISR_H
#define ISR_H

#include <stdint.h>

// ISR/IRQ handler function type
typedef void (*isr_t)(void);

// Initialize IDT and ISRs
void isr_install();

// Timer handler (defined in timer.c)
void timer_handler();

#endif

