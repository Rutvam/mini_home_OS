#include "../../function/function.h"
#include "../../../data/global_value.h"
#include "./handler.h"

extern void keyboard_handler_asm();

int SHIFT = 0;

void init_keyboard(void)
{
	if (!var.isQEMU) {
		// 1. Envoyer la commande
		ps2_send(0xF0);
	
		// 2. Attendre ACK
		uint8_t response = ps2_read();
	
		if (response == 0xFA)
		{
			// 3. Demander le Scancode Set actuel
			ps2_send(0x00);

			// 4. Lire la réponse
			response = ps2_read();

			if (response == 0xFA)
			{
				uint8_t set = ps2_read();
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
	print("[ ... ] Keyboard init\n");
	char *buffer;
	buffer = kmalloc(6*sizeof(char));
	memcpy(
		(void *)var.key.config.current_layout,
		var.key.layout.qwertz_german,
		sizeof(var.key.layout.qwertz_german_swiss)
	);
	print("de = german\nde-ch = german swiss\nfr-ch = french swiss\nInput in qwertz german.\n>> ");
	for (int n = 0; var.scancode != var.key.ENTER.SCC_press; n++) {
		if (var.scancode < 0x80 && var.last_scancode != var.ethendu.SCC_prefix && var.scancode > 0 && n < 5)
		{
			char c = var.key.layout.qwertz_german[0][var.scancode];
			print("%c", c);
			buffer[n] = c;
		}
		n++;
		screen_analyze();
		__asm__ __volatile__("hlt");
		read_keyboard();
	}
	if (!strcmp(buffer, "de-ch")) {
		memcpy(
			(void *)var.key.config.current_layout,
			var.key.layout.qwertz_german_swiss,
			sizeof(var.key.layout.qwertz_german_swiss)
		);
		print("german swiss qwertz keyboard\n");
	} else if (!strcmp(buffer, "fr-ch")) {
		memcpy(
			(void *)var.key.config.current_layout,
			var.key.layout.qwertz_french_swiss,
			sizeof(var.key.layout.qwertz_french_swiss)
		);
		print("french swiss qwertz keyboard\n");
	} else if (!strcmp(buffer, "de")) {
		memcpy(
			(void *)var.key.config.current_layout,
			var.key.layout.qwertz_german,
			sizeof(var.key.layout.qwertz_german)
		);
		print("german qwertz keyboard\n");
	}
	var.cursor.position = 0;
	var.cursor.x = 0;
	var.cursor.y = 0;
	clear();
	print("\tset %d\n", var.key.config.set);
	kfree(buffer);
}



void keyboard_handler_c(void)
{
	__asm__ __volatile__("inb $0x60, %0" : "=a"(var.scancode));
	var.last_scancode = var.scancode;
	__asm__ __volatile__("outb %0, %1" : : "a"((uint8_t)0x20), "d"((uint16_t)0x20));
}
