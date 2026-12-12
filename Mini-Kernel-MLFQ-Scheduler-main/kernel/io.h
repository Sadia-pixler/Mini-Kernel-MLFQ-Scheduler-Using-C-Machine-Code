#ifndef IO_H
#define IO_H

#include <stdint.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

void clear_screen(void);
void put_char_at(char c, int row, int col);
void print_at(const char *s, int row);
void print_at_col(const char *s, int row, int col);
void outb(uint16_t port, uint8_t value);

#endif

