# Mini Kernel with MLFQ Scheduler

## Overview

This project is a minimal operating system kernel developed in C and x86 Assembly that boots directly in QEMU. The system includes a custom bootloader, kernel initialization, process management, timer-driven execution, and a Multi-Level Feedback Queue (MLFQ) scheduler.

The kernel demonstrates fundamental operating system concepts including bootstrapping, process scheduling, context management, and priority-based CPU allocation.

## Features

* Custom x86 bootloader
* Bare-metal kernel execution
* QEMU-based emulation and testing
* Process creation and management
* Multi-Level Feedback Queue (MLFQ) scheduling
* Three priority levels:

  * High Priority Queue
  * Medium Priority Queue
  * Low Priority Queue
* Timer-driven scheduling ticks
* Dynamic process promotion and demotion
* Real-time scheduler visualization
* Kernel status and execution tracking

## System Architecture

### Boot Process

1. BIOS loads the bootloader.
2. The bootloader loads the kernel into memory.
3. Control is transferred to the kernel entry point.
4. The kernel initializes system components.
5. Processes are created and registered with the scheduler.
6. The MLFQ scheduler manages CPU allocation until all processes complete.

### Kernel Initialization

During startup, the kernel:

* Clears the screen
* Displays kernel information
* Initializes process structures
* Adds processes to scheduler queues
* Starts timer-based scheduling
* Executes processes until completion

## Scheduler Design

The kernel implements a Multi-Level Feedback Queue (MLFQ) scheduler using three priority levels.

### High Priority Queue

* New processes start here.
* Receives the shortest response time.
* Processes consume small time slices.

### Medium Priority Queue

* Processes are demoted after exhausting high-priority time slices.
* Balanced scheduling behavior.

### Low Priority Queue

* Long-running CPU-bound processes eventually reach this queue.
* Prevents starvation while maintaining fairness.

The scheduler executes processes on every timer tick and updates queue assignments according to MLFQ scheduling rules.

## Process Execution

Three sample processes are created during kernel startup:

* Process 0
* Process 1
* Process 2

The scheduler repeatedly selects the highest-priority runnable process and updates its execution state until all processes complete.

## Technologies Used

* C
* x86 Assembly
* QEMU Emulator
* GNU Toolchain (GCC, LD, NASM)
* Linux Development Environment

## Learning Objectives

This project was developed to gain practical experience with:

* Operating System Fundamentals
* Bootloaders and Kernel Development
* CPU Scheduling Algorithms
* Low-Level Memory and Hardware Interaction
* Process Management
* Bare-Metal Programming
* Systems Programming in C and Assembly

## Output

<img width="377" height="232" alt="myOS" src="https://github.com/user-attachments/assets/14875f7d-d7d3-47e3-bd97-5c7a0d3c90fa" />



## Running the Project

### Build

```bash
make
```

### Launch in QEMU

```bash
qemu-system-i386 -drive format=raw,file=os-image.bin
```




