#include "io.h"

static volatile char *vga = (volatile char*)0xB8000;

void clear_screen(void) {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga[i*2] = ' ';
        vga[i*2 + 1] = 0x07;
    }
}

void put_char_at(char c, int row, int col) {
    if (row < 0 || row >= VGA_HEIGHT || col < 0 || col >= VGA_WIDTH) return;
    int idx = (row * VGA_WIDTH + col) * 2;
    vga[idx] = c;
    vga[idx + 1] = 0x07;
}

void print_at(const char *s, int row) {
    int col = 0;
    while (*s)
        put_char_at(*s++, row, col++);
}

void print_at_col(const char *s, int row, int col) {
    while (*s)
        put_char_at(*s++, row, col++);
}

void outb(uint16_t port, uint8_t value) {
    asm volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

