#include "../../function/function.h"
#include "./handler.h"

extern void isr_gp_handler_asm();

void isr_gp_handler_c(void) {
	printo("[ ERREUR FATALE ] General Protection Fault (#GP) détecté!\r\n");
	while (1) {
		__asm__ __volatile__("hlt");
	}
}
