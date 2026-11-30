#include <stdint.h>
#ifndef PRINT_FUNCTION_H
#define PRINT_FUNCTION_H

// extern int cursor_x;
// extern int cursor_y;

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include "./print_function.h"
#include "../function.h"
#include "../../data/global_value.h"
#include "../../data/graphics_value/police.h"
#include "../memory/memory.h"

static inline void serial_putc(char c);
static inline uint32_t *get_fb(void);
static inline int get_screen_width(void);
static inline int get_screen_height(void);
static inline int get_screen_pitch(void);
void NO_print(const char *text, ...);
static void *fast_memmove(void *dest, const void *src, size_t n);
void clear_screen(void);
void scroll(void);
void print_outb(const char *text, ...);
void print(const char *text, ...);

#endif
