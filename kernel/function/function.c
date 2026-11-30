#include "./function.h"
#include "./math/math.h"
#include "./random/random.h"
#include "./memory/memory.h"
#include "./graphics/graphics.h"
#include "./print_function/print_function.h"
#include "../idt/IDT.h"
#include "../idt/handler/handler.h"
#include "../gdt/GDT.h"
#include "../data/global_value.h"
#include "../data/key_position/key_possition.h"
#include "../data/graphics_value/police.h"
#include "../shell/main_shell.h"

// Warning x y cursor are use for the FB and the position cursor is use for the VB
void convert(char from[4], char to[3])
{
	int x_buffer;
	int y_buffer;
	if (my.cmp.string(from, "VB") && my.cmp.string(to, "FB")) {
		x_buffer = var.cursor.position % var.screen.VBWidth;
		y_buffer = var.cursor.position / var.screen.VBWidth;
		var.cursor.x = x_buffer * var.screen.caracter_width;
		var.cursor.y = y_buffer * var.screen.caracter_height;
	} else if (my.cmp.string(from, "FB") && my.cmp.string(to, "VB")) {
		x_buffer = var.cursor.x/var.screen.caracter_width;
		y_buffer = var.cursor.y/var.screen.caracter_height;
		var.cursor.position = (y_buffer * var.screen.VBWidth + x_buffer);
	} else if (my.cmp.string(from, "FB") && my.cmp.string(to, "0")) {
		var.cursor.x = 0;
		var.cursor.y = 0;
	} else if (my.cmp.string(from, "VB") && my.cmp.string(to, "0")) {
		var.cursor.position = 0;
	} else if (my.cmp.string(from, "all") && my.cmp.string(to, "0")) {
		var.cursor.x = 0;
		var.cursor.y = 0;
		var.cursor.position = 0;
	}
}

void video_buffer_writer(int coordination, char caracter, uint32_t font_color, uint32_t background_color, uint32_t bold, uint32_t italic, uint32_t underline, uint32_t strikethrought)
{
	var.screen.VB.character[coordination] = caracter;
	var.screen.VB.fg_color[coordination]  = font_color;
	var.screen.VB.bg_color[coordination]  = background_color;
	var.screen.VB.bold[coordination]      = bold;
	var.screen.VB.italic[coordination]    = italic;
	var.screen.VB.underline[coordination] = underline;
	var.screen.VB.line[coordination]      = strikethrought;
}

void scroll_video(void)
{
    scroll();
}

int string(const char *first_string, const char *second_string)
{
	while (*first_string && *second_string && *first_string == *second_string)
	{
		first_string++;
		second_string++;
	}
	return (unsigned char)*first_string - (unsigned char)*second_string;
}

int key(uint8_t value, uint8_t SCC_press, uint8_t SCC_release, uint8_t need_ethendu, uint8_t last_scancode)
{
	if (var.ethendu.value == need_ethendu)
	{
		if (SCC_press == last_scancode) {
			return 1;
		} else if (SCC_release == last_scancode) {
			return 0;
		}
	}
	return value;
}



int time(void)
{
	var.params->RTServices->GetTime(&var.params->BootTime, NULL);
	my.init.time();
	return var.time.second * my.math.pow(60, 0) + var.time.minute * my.math.pow(60, 1) + var.time.hour * my.math.pow(60, 2);
}

void init_time()
{
	var.time.day = var.params->BootTime.Day;
	var.time.hour = var.params->BootTime.Hour;
	var.time.year = var.params->BootTime.Year;
	var.time.month = var.params->BootTime.Month;
	var.time.minute = var.params->BootTime.Minute;
	var.time.second = var.params->BootTime.Second;
}

void init_var()
{
	my.function.memcpy((void *)var.key.layout.qwertz_german, qwertz.german, sizeof(qwertz.german));
	my.function.memcpy((void *)var.key.layout.qwertz_german_swiss, qwertz.german_swiss, sizeof(qwertz.german_swiss));
	my.function.memcpy((void *)var.key.layout.qwertz_french_swiss, qwertz.french_swiss, sizeof(qwertz.french_swiss));
	var.key.TAB.value = 0;
	var.key.TAB.SCC_press = 0x0F;
	var.key.TAB.SCC_release = 0x8F;
	var.key.ALT_L.value = 0;
	var.key.ALT_L.SCC_press = 0x38;
	var.key.ALT_L.SCC_release = 0xB8;
	var.key.ALT_L.need_ethendu = 0;
	var.key.ALT_R.value = 0;
	var.key.ALT_R.SCC_press = 0x38;
	var.key.ALT_R.SCC_release = 0xB8;
	var.key.ALT_R.need_ethendu = 1;
	var.key.DELET.value = 0;
	var.key.DELET.SCC_press = 0x0E;
	var.key.DELET.SCC_release = 0x8E;
	var.key.DELET.need_ethendu = 1;
	var.key.ENTER.value = 0;
	var.key.ENTER.SCC_press = 0x1C;
	var.key.ENTER.SCC_release = 0x9C;
	var.key.ENTER.need_ethendu = 0;
	var.key.MAJ_L.value = 0;
	var.key.MAJ_L.SCC_press = 0x2A;
	var.key.MAJ_L.SCC_release = 0xAA;
	var.key.MAJ_L.need_ethendu = 0;
	var.key.MAJ_R.value = 0;
	var.key.MAJ_R.SCC_press = 0x36;
	var.key.MAJ_R.SCC_release = 0xB6;
	var.key.MAJ_R.need_ethendu = 0;
	var.key.CTRL_L.value = 0;
	var.key.CTRL_L.SCC_press = 0x1D;
	var.key.CTRL_L.SCC_release = 0x9D;
	var.key.CTRL_L.need_ethendu = 0;
	var.key.CTRL_R.value = 0;
	var.key.CTRL_R.SCC_press = 0x1D;
	var.key.CTRL_R.SCC_release = 0x9D;
	var.key.CTRL_R.need_ethendu = 1;
	var.key.FLECHE_L.value = 0;
	var.key.FLECHE_L.SCC_press = 0x4B;
	var.key.FLECHE_L.SCC_release = 0xCB;
	var.key.FLECHE_L.need_ethendu = 1;
	var.key.FLECHE_R.value = 0;
	var.key.FLECHE_R.SCC_press = 0x4D;
	var.key.FLECHE_R.SCC_release = 0xCD;
	var.key.FLECHE_R.need_ethendu = 1;
	var.key.FLECHE_T.value = 0;
	var.key.FLECHE_T.SCC_press = 0x48;
	var.key.FLECHE_T.SCC_release = 0xC8;
	var.key.FLECHE_T.need_ethendu = 1;
	var.key.FLECHE_B.value = 0;
	var.key.FLECHE_B.SCC_press = 0x50;
	var.key.FLECHE_B.SCC_release = 0xD0;
	var.key.FLECHE_B.need_ethendu = 1;
	var.key.CAPS_LOCK.value = 0;
	var.key.CAPS_LOCK.SCC_press = 0x3A;
	var.key.CAPS_LOCK.SCC_release = 0xBA;
	var.key.CAPS_LOCK.need_ethendu = 0;
	var.knopf.pong.name = "Pong";
	var.knopf.pong.value = 0;
	var.knopf.shell.name = "Shell";
	var.knopf.shell.value = 1;
	var.knopf.shutdown.name = "Shutdown";
	var.knopf.shutdown.value = 0;

	// FB
	var.screen.FB = (uint32_t *)(uintptr_t)var.params->GPU_Configs.FrameBuffer;
	var.screen.police = police;
	var.screen.caracter_width = 8;
	var.screen.caracter_height = 12;
	var.screen.FBWidth = (int)var.params->GPU_Configs.width;
	var.screen.FBHeight = (int)var.params->GPU_Configs.height;
	var.screen.FBSize = (int)var.params->GPU_Configs.FrameBuffer_Size;
	var.screen.FBPitch = (int)var.params->GPU_Configs.pitch;

	// VB
	var.screen.VBWidth = var.screen.FBWidth / var.screen.caracter_width;
	var.screen.VBHeight = var.screen.FBHeight / var.screen.caracter_height;
	var.screen.VBSize = var.screen.VBWidth * var.screen.VBHeight;
	var.screen.VB.character = my.function.malloc(sizeof(char)*var.screen.VBSize);
	var.screen.VB.fg_color = my.function.malloc(sizeof(uint32_t)*var.screen.VBSize);
	var.screen.VB.bg_color = my.function.malloc(sizeof(uint32_t)*var.screen.VBSize);
	var.screen.VB.bold = my.function.malloc(sizeof(uint8_t)*var.screen.VBSize);
	var.screen.VB.italic = my.function.malloc(sizeof(uint8_t)*var.screen.VBSize);
	var.screen.VB.underline = my.function.malloc(sizeof(uint8_t)*var.screen.VBSize);
	var.screen.VB.line = my.function.malloc(sizeof(uint8_t)*var.screen.VBSize);

	var.cursor.position = 0;
	var.cursor.y = 0;
	var.cursor.x = 0;
	var.command.shutdown = "shutdown";
	var.command.exit = "exit";
	var.command.clear = "clear";
	var.command.clist = "clist";
	var.ethendu.value = 0;
	var.ethendu.SCC_prefix = 0xE0;
	my.init.time();
}

struct MY_FUNCTION my;

void init_function(int is_qemu)
{
	my.inb = inb;
	my.outb = outb;
	my.shell = main_shell;
	my.cmp.key = key;
	my.ps2.send = ps2_send;
	my.ps2.read = ps2_read;
	my.ps2.read_keyboard = read_keyboard;
	my.cmp.string = string;
	my.math.pow = pow;
	my.init.time = init_time;
	my.init.IDT = init_idt;
	my.init.GDT = gdt_init;
	my.init.keyboard = keyboard_init;
	my.init.var = init_var;
	my.print.basic = print;
	my.random.randint = randint;
	my.screen.convert = convert;
	my.screen.analyse = screen_analyze;
	my.screen.video_buffer_writer = video_buffer_writer;
	my.function.time = time;
	my.function.free = kfree;
	my.function.clear = clear_screen;
	my.function.scroll = scroll_video;
	my.function.memcpy = memcpy;
	my.function.malloc = kmalloc;
	my.interrupt.pic_remap = pic_remap;
	my.interrupt.set_idt_gate = set_idt_gate;
	if (is_qemu) {
		my.print.outb = print_outb;
	} else {
		my.print.outb = NO_print;
	}
	seed_random(my.function.time());
	return;
}
