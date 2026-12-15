#include <stdint.h>
#include <stdarg.h>
#include <stddef.h>
#ifndef FUNCTION_KERNEL_H
#define FUNCTION_KERNEL_H

// ./kernel/core/function/logic/strcmp.c
int strcmp(const char *first_string, const char *second_string);

// ./kernel/core/function/graphics/clear.c
void clear(void);

// ./kernel/core/function/graphics/scroll.c
void scroll(void);

// ./kernel/core/function/graphics/screen_analyze.c
void screen_analyze(void);

// ./kernel/core/function/math/math.c
int power(int base, int exposant);

// ./kernel/core/function/memory/memset.c
void *memset(void *ptr, int value, size_t num);

// ./kernel/core/function/memory/memcpy.c
void *memcpy(void *dest, const void *src, size_t num);

// ./kernel/core/function/memory/memmove.c
void *memmove(void *dest, const void *src, size_t num);

// ./kernel/core/function/memory/alloc/alloc.c
void *kmalloc(size_t size);
void kfree(void *ptr);
void *kcalloc(size_t count, size_t size);
void *krealloc(void *ptr, size_t size);

// ./kernel/core/function/print_function/print_function.c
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

// ./kernel/core/function/random/random.c
void seed_random(unsigned int seed);
int rand();
int randint(int min, int max);

extern void outb (unsigned short port, unsigned char value);
extern uint8_t inb (uint16_t port);

void init_function(int is_qemu);

void init_time();

void init_var();

extern void (*printo)(const char *format, ...);

void video_buffer_writer(int coordination, char caracter, uint32_t font_color, uint32_t background_color, uint32_t bold, uint32_t italic, uint32_t underline, uint32_t strikethrought);

int time(void);

void convert_cursor(char *from, char *to);

#endif
