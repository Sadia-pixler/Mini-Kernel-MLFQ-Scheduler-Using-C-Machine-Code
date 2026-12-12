# Mini-Kernel: MLFQ Scheduler

A Mini Operating System Kernel project focused on implementing and exploring the **Multi-Level Feedback Queue (MLFQ) CPU Scheduling Algorithm**.

## Overview

Mini-Kernel: MLFQ Scheduler is an educational operating system development project designed to explore fundamental OS concepts, kernel architecture, boot processes, and CPU scheduling.

The project provides a foundation for understanding how operating systems manage processes and allocate CPU time through the Multi-Level Feedback Queue scheduling approach.

## Project Objectives

- Understand the basic architecture of an operating system.
- Explore kernel development and bootloader functionality.
- Study Multi-Level Feedback Queue (MLFQ) scheduling.
- Understand process scheduling and CPU resource allocation.
- Explore low-level system programming and kernel compilation.

## Repository Structure

```text
Mini-Kernel-MLFQ-Scheduler/
│
├── boot/              # Boot-related components
├── future/            # Additional project components
├── kernel/            # Kernel source files
├── LICENSE            # Project license
├── Makefile           # Build configuration
├── README.md          # Project documentation
├── floppy.img         # Floppy disk image
├── kernel.bin         # Kernel binary
├── kernel_flat.bin    # Flat kernel binary
├── linker.ld          # Linker script
└── loader.bin         # Loader binary
```

## Core Concept: MLFQ Scheduling

Multi-Level Feedback Queue (MLFQ) is a CPU scheduling algorithm that uses multiple priority queues to manage processes.

Its main principles include:

- Multiple queues with different priority levels.
- Different time slices for different priority queues.
- Dynamic priority adjustment.
- Feedback-based process scheduling.

MLFQ aims to balance responsiveness and CPU utilization by adjusting process priorities according to their execution behavior.

## Development Environment

The project is intended for an x86-based educational kernel development environment.

Tools and technologies to be verified against the project build configuration:

- Ubuntu Linux
- GCC
- GNU Make
- NASM
- QEMU
- Bootloader and linker tools

## Installation

### 1. Clone the repository

```bash
git clone YOUR_REPOSITORY_URL
```

### 2. Navigate to the project directory

```bash
cd Mini-Kernel-MLFQ-Scheduler
```

### 3. Install development tools

```bash
sudo apt update
sudo apt install build-essential gcc make nasm qemu-system-x86
```

## Building the Project

Review the provided Makefile to identify the available build targets.

If the Makefile defines a default build target, compile using:

```bash
make
```

## Running the Kernel

The execution command depends on the bootloader and disk-image configuration.

The generated kernel image can be tested using an appropriate emulator such as QEMU once the correct boot configuration has been identified.

## Learning Outcomes

This project provides practical exposure to:

- Operating system architecture.
- Kernel and bootloader organization.
- CPU scheduling algorithms.
- Process management concepts.
- Low-level programming.
- Kernel compilation and emulation.

## Future Improvements

- Extend process
