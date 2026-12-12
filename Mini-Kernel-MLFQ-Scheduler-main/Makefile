# ==============================
# Tools
# ==============================
ASM     = nasm
CC      = gcc
LD      = ld
OBJCOPY = objcopy
QEMU    = qemu-system-i386

# ==============================
# Flags
# ==============================
CFLAGS  = -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector
LDFLAGS = -m elf_i386 -T linker.ld

# ==============================
# Files
# ==============================
STAGE1  = boot/boot.bin
STAGE2  = loader.bin

KERNEL_ELF  = kernel.bin
KERNEL_FLAT = kernel_flat.bin

FLOPPY = floppy.img

KERNEL_OBJS = \
	kernel/kernel.o \
	kernel/process.o \
	kernel/scheduler.o \
	kernel/timer.o \
	kernel/io.o \
	kernel/kernel_entry.o \
	kernel/switch.o \
	future/idt.o \
	future/isr.o

# ==============================
# Default target
# ==============================
all: $(FLOPPY)

# ==============================
# Stage 1 Bootloader
# ==============================
$(STAGE1): boot/boot.asm
	$(ASM) -f bin $< -o $@

# ==============================
# Stage 2 Loader
# ==============================
$(STAGE2): boot/loader.asm
	$(ASM) -f bin $< -o $@

# ==============================
# Kernel objects
# ==============================
kernel/%.o: kernel/%.c
	$(CC) $(CFLAGS) -c $< -o $@

kernel/kernel_entry.o: kernel/kernel_entry.asm
	$(ASM) -f elf32 $< -o $@

kernel/switch.o: kernel/switch.asm
	$(ASM) -f elf32 $< -o $@

future/idt.o: future/idt.asm
	$(ASM) -f elf32 $< -o $@

future/isr.o: future/isr.asm
	$(ASM) -f elf32 $< -o $@

# ==============================
# Link kernel ELF
# ==============================
$(KERNEL_ELF): $(KERNEL_OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

# ==============================
# Convert kernel ELF to flat binary
# ==============================
$(KERNEL_FLAT): $(KERNEL_ELF)
	$(OBJCOPY) -O binary $< $@

# ==============================
# Build floppy image
# ==============================
$(FLOPPY): $(STAGE1) $(STAGE2) $(KERNEL_FLAT)
	dd if=/dev/zero of=$(FLOPPY) bs=512 count=2880
	dd if=$(STAGE1) of=$(FLOPPY) conv=notrunc
	dd if=$(STAGE2) of=$(FLOPPY) bs=512 seek=1 conv=notrunc
	dd if=$(KERNEL_FLAT) of=$(FLOPPY) bs=512 seek=2 conv=notrunc

# ==============================
# Run
# ==============================
run: $(FLOPPY)
	$(QEMU) -fda $(FLOPPY) -m 512

# ==============================
# Clean
# ==============================
clean:
	rm -f \
		boot/*.bin \
		loader.bin \
		kernel/*.o \
		future/*.o \
		kernel.bin \
		kernel_flat.bin \
		floppy.img

.PHONY: all run clean

