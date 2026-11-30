#include <stdint.h>
#ifndef HANDLER_H
#define HANDLER_H

extern volatile uint8_t last_scancode;
extern const unsigned char qwertz_german[3][128];
void keyboard_handler_c(void);
void keyboard_init(void);
extern void keyboard_handler_asm(void);

void ps2_send(uint8_t value);
uint8_t ps2_read(void);
void read_keyboard(void);

extern void isr_gp_handler_asm();
void isr_gp_handler_c(void);

#endif
