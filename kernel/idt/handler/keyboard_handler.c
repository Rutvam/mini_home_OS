#include "../../function/function.h"
#include "../../data/global_value.h"
#include "./handler.h"

extern void keyboard_handler_asm();

int SHIFT = 0;

void keyboard_init(void)
{
	if (!var.isQEMU) {
		// 1. Envoyer la commande
		my.ps2.send(0xF0);
	
		// 2. Attendre ACK
		uint8_t response = my.ps2.read();
	
		if (response == 0xFA)
		{
			// 3. Demander le Scancode Set actuel
			my.ps2.send(0x00);

			// 4. Lire la réponse
			response = my.ps2.read();

			if (response == 0xFA)
			{
				uint8_t set = my.ps2.read();
				if (1 <= set && set <= 3) {
					var.key.config.set = set;
				} else {
					var.key.config.set = 0;
				}
			}
		}
	} else if (var.isQEMU) {
		var.key.config.set = 1;
	}
	var.cursor.position = 0;
	var.cursor.y = 0;
	var.cursor.x = 0;
	my.print.basic("[ %s...%s ] Keyboard init\n", "\033[31m", "\033[0m");
	char buffer[6] = {0};
	my.print.basic("de = german\nde-ch = german swiss\nfr-ch = french swiss\nInput in qwertz german.\n>> ");
	for (int n = 0; var.scancode != var.key.ENTER.SCC_press; n++) {
		if (var.scancode < 0x80 && var.last_scancode != var.ethendu.SCC_prefix && var.scancode > 0 && n < 5)
		{
			char c = var.key.layout.qwertz_german[0][var.scancode];
			my.print.basic("%c", c);
			buffer[n] = c;
		}
		n++;
		my.screen.analyse();
		__asm__ __volatile__("hlt");
		my.ps2.read_keyboard();
	}
	if (!my.cmp.string(buffer, "de-ch")) {
		my.function.memcpy(
			(void *)var.key.config.current_layout,
			var.key.layout.qwertz_german_swiss,
			sizeof(var.key.layout.qwertz_german_swiss)
		);
		my.print.basic("german swiss qwertz keyboard\n");
	} else if (!my.cmp.string(buffer, "fr-ch")) {
		my.function.memcpy(
			(void *)var.key.config.current_layout,
			var.key.layout.qwertz_french_swiss,
			sizeof(var.key.layout.qwertz_french_swiss)
		);
		my.print.basic("french swiss qwertz keyboard\n");
	} else if (!my.cmp.string(buffer, "de")) {
		my.function.memcpy(
			(void *)var.key.config.current_layout,
			var.key.layout.qwertz_german,
			sizeof(var.key.layout.qwertz_german)
		);
		my.print.basic("german qwertz keyboard\n");
	}
	var.cursor.position = 0;
	var.cursor.x = 0;
	var.cursor.y = 0;
	my.function.clear();
	my.print.basic("[ \033[31mOK\033[0m ] Keyboard init \n");
	my.print.basic("\tset %d\n", var.key.config.set);
}



void keyboard_handler_c(void)
{
	__asm__ __volatile__("inb $0x60, %0" : "=a"(var.scancode));
	var.last_scancode = var.scancode;
	__asm__ __volatile__("outb %0, %1" : : "a"((uint8_t)0x20), "d"((uint16_t)0x20));
}
