#include <stdint.h>
#include "./core/idt/handler/handler.h"
#include "./core/idt/IDT.h"
#include "./core/gdt/GDT.h"
#include "./core/function/function.h"
#include "./data/global_value.h"

#include "./pong/main_pong.h"
#include "./shutdown/main_shutdown.h"


void print_cursor(void)
{
	struct cursor_buffer {
		char 		*character;
		uint32_t	*fg_color;
		uint32_t	*bg_color;
		uint8_t		*bold;
		uint8_t		*italic;
		uint8_t		*underline;
		uint8_t		*line;
	} cb = {
		.character = kmalloc(sizeof(char)),
		.fg_color = kmalloc(sizeof(uint32_t)),
		.bg_color = kmalloc(sizeof(uint32_t)),
		.bold = kmalloc(sizeof(uint8_t)),
		.italic = kmalloc(sizeof(uint8_t)),
		.underline = kmalloc(sizeof(uint8_t)),
		.line = kmalloc(sizeof(uint8_t))
	};
	init_time();
	int actual = var.time.second;
	switch(var.cursor.print)
	{
		case 1:
			cb.character[0] = var.screen.VB.character[var.cursor.position];
			cb.fg_color[0] = var.screen.VB.fg_color[var.cursor.position];
			cb.bg_color[0] = var.screen.VB.bg_color[var.cursor.position];
			cb.bold[0] = var.screen.VB.bold[var.cursor.position];
			cb.italic[0] = var.screen.VB.italic[var.cursor.position];
			cb.underline[0] = var.screen.VB.underline[var.cursor.position];
			cb.line[0] = var.screen.VB.line[var.cursor.position];
			video_buffer_writer(
				var.cursor.position,
				'_',
				0xFF000000,
				0xFF000000,
				0x00,
				0x00,
				0x01,
				0x00
			);
			while (var.time.second == actual)
			{
				time();
				init_time();
			};
			var.cursor.print = 0;
			break;
		case 0:
			video_buffer_writer(
				var.cursor.position,
				cb.character[0],
				cb.fg_color[0],
				cb.bg_color[0],
				cb.bold[0],
				cb.italic[0],
				cb.underline[0],
				cb.line[0]
			);
			while (var.time.second == actual)
			{
				time();
				init_time();
			};
			var.cursor.print = 1;
			break;
		default:
			var.cursor.print = 0;
			break;
	}
	kfree(cb.character);
	kfree(cb.fg_color);
	kfree(cb.bg_color);
	kfree(cb.bold);
	kfree(cb.italic);
	kfree(cb.underline);
	kfree(cb.line);
};

// Dans kernel.c
int main(struct LOADER_PARAMS *params)
{
	int is_qemu = 1;
	if (params == 0)
	{
		printo("[ X ] Params\r\n");
		while (1);
	}
	var.params = params; // save params

	init_function(is_qemu);
	// Warning don't move this next function befor `my.init.function`!!!

	init_gdt();

	pic_remap();
	set_idt_gate(0x21, (uint64_t)&keyboard_handler_asm);
	set_idt_gate(0x0D, (uint64_t)&isr_gp_handler_asm);
	init_idt();
	__asm__ __volatile__("sti");
	init_var();
	var.isQEMU = is_qemu;
	clear();
	init_keyboard();

	clear();
	print("[ OK ] Main\n");
	print("[ OK ] Params\n");
	print("\tUEFI version: %x\n", var.params->UEFI_Version);
	print("\tBootloader version: %x %x\n", var.params->Bootloader_MajorVersion, var.params->Bootloader_MinorVersion);
	print("[ OK ] Function initialiation\n");
	print("[ OK ] Create GDT\n");
	print("[ OK ] Variable initialiation\n");
	print("[ OK ] Graphic Test\r");
	print("[ OK ] Keyboard init \n");
	print("[ OK ] Can Start\r");

	convert_cursor("all", "0");
	int ac = 0;
	int SHIFT = 0;
	while (1)
	{
		screen_analyze();
		// main_shell();
		// print_cursor();
		read_keyboard();
		time();
		if (var.params->BootTime.Second != var.time.second)
		{
			init_time();
			convert_cursor("all", "0");
			print("%d - %d - %d %d:%d.%d", var.time.day, var.time.month, var.time.year, var.time.hour, var.time.minute, var.time.second);
		}

		// Thirt step: action var special keys
		if (var.key.ENTER.value == 1)
		{
			print("\n");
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
			print("\b");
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
				print("%c", ascii);
			}
		}
		break;
	}
	main_shutdown();

    return 0;
}
