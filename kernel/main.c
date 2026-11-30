#include <stdint.h>
#include "./idt/handler/handler.h"
#include "./function/function.h"
#include "./data/global_value.h"
#include "./pong/main_pong.h"
#include "./function/graphics/graphics.h"
#include "./shutdown/main_shutdown.h"

struct cursor_buffer
{
	uint16_t character;
	uint32_t fg_color;
	uint32_t bg_color;
	uint8_t  bold;
	uint8_t  italic;
	uint8_t  underline;
	uint8_t  line;
};

void print_cursor(void)
{
	struct cursor_buffer cb;
	my.init.time();
	int actual = var.time.second;
	switch(var.cursor.print)
	{
		case 1:
			cb.character = var.screen.VB.character[var.cursor.position];
			cb.fg_color = var.screen.VB.fg_color[var.cursor.position];
			cb.bg_color = var.screen.VB.bg_color[var.cursor.position];
			cb.bold = var.screen.VB.bold[var.cursor.position];
			cb.italic = var.screen.VB.italic[var.cursor.position];
			cb.underline = var.screen.VB.underline[var.cursor.position];
			cb.line = var.screen.VB.line[var.cursor.position];
			my.screen.video_buffer_writer(
				var.cursor.position,
				'_',
				0xFF000000,
				0xFF000000,
				0,
				0,
				1,
				0
			);
			while (var.time.second == actual)
			{
				my.function.time();
				my.init.time();
			}
			var.cursor.print = 0;
			break;
		case 0:
			my.screen.video_buffer_writer(
				var.cursor.position,
				cb.character,
				cb.fg_color,
				cb.bg_color,
				cb.bold,
				cb.italic,
				cb.underline,
				cb.line
			);
			while (var.time.second == actual)
			{
				my.function.time();
				my.init.time();
			}
			var.cursor.print = 1;
			break;
		default:
			var.cursor.print = 0;
			break;
	}
}

// Dans kernel.c
int main(struct LOADER_PARAMS *params)
{
	int is_qemu = 1;
	if (params == 0)
	{
		my.print.outb("[ X ] Params\r\n");
		while (1);
	}
	var.params = params; // save params

	my.init.function = init_function; // init the init function.
	my.init.function(is_qemu);
	// Warning don't move this next function befor `my.init.function`!!!
	my.print.outb("[ OK ] Main\r\n");
	my.print.outb("[ OK ] Params\r\n");
	my.print.outb("[ OK ] Function initialiation\r\n");

	my.init.GDT();
	my.print.outb("[ OK ] Create GDT\r\n");

	my.interrupt.pic_remap();
	my.interrupt.set_idt_gate(0x21, (uint64_t)&keyboard_handler_asm);
	my.interrupt.set_idt_gate(0x0D, (uint64_t)&isr_gp_handler_asm);
	my.init.IDT();
	__asm__ __volatile__("sti");
	

	my.init.var();
	var.isQEMU = is_qemu;
	my.print.outb("[ OK ] Variable initialiation\r\n");

	my.function.clear();
	my.print.outb("[ OK ] Graphic Test\n\r");

	my.init.keyboard();
	my.print.outb("[ OK ] Can Start\n\r");

	my.function.clear();
	my.screen.convert("all", "0");
	my.print.outb("[ OK ] Can Start\n\r");
	int ac = 0;
	int SHIFT = 0;
	while (1)
	{
		// my.shell();
		// print_cursor();
		my.ps2.read_keyboard();
		my.function.time();
		if (var.params->BootTime.Second != var.time.second)
		{
			my.init.time();
			my.screen.convert("all", "0");
			my.print.basic("%d - %d - %d %d:%d.%d", var.time.day, var.time.month, var.time.year, var.time.hour, var.time.minute, var.time.second);
			my.screen.analyse();
		}

		// Thirt step: action var special keys
		if (var.key.ENTER.value == 1)
		{
			my.print.basic("\n");
			var.key.ENTER.value = 0;
			ac = 1;
		}

		if (var.key.FLECHE_L.value == 1)
		{
			var.cursor.position--;
			var.key.FLECHE_L.value = 0;
			ac = 1;
		}

		if (var.key.FLECHE_R.value == 1)
		{
			var.cursor.position++;
			var.key.FLECHE_R.value = 0;
			ac = 1;
		}

		if (var.key.FLECHE_T.value == 1 && var.cursor.position > var.screen.VBWidth)
		{
			var.cursor.position-=var.screen.VBWidth;
			var.key.FLECHE_T.value = 0;
			ac = 1;
		}

		if (var.key.FLECHE_B.value == 1 && var.cursor.position < var.screen.VBWidth)
		{
			var.cursor.position += var.screen.VBWidth;
			var.key.FLECHE_B.value = 0;
			ac = 1;
		}
	
		if (var.key.DELET.value == 1)
		{
			my.print.basic("\b");
			ac = 1;
		}
		
		if (var.key.CAPS_LOCK.value) {
			SHIFT = 1;
		} else if (!var.key.CAPS_LOCK.value) {
			if (var.key.MAJ_L.value || var.key.MAJ_R.value) {
				SHIFT = 1;
			} else if (!var.key.MAJ_L.value && !var.key.MAJ_R.value) {
				SHIFT = 0;
			}
		}

		// Last step: Print a char
		if (var.scancode < 0x80 && !ac)
		{
			unsigned char ascii = var.key.config.current_layout[SHIFT][var.scancode];
	
			if (ascii != 0)
			{
				my.print.basic("%c", ascii);
			}
		}
	}
	my.function.free(var.screen.VB.character);
	my.function.free(var.screen.VB.fg_color);
	my.function.free(var.screen.VB.bg_color);
	my.function.free(var.screen.VB.bold);
	my.function.free(var.screen.VB.italic);
	my.function.free(var.screen.VB.underline);
	my.function.free(var.screen.VB.line);

    return 0;
}
