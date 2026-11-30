#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include "./print_function.h"
#include "../function.h"
#include "../../data/global_value.h"
#include "../../data/graphics_value/police.h"
#include "../memory/memory.h"

static inline void serial_putc(char c)
{
	if (my.outb)
	{
		my.outb(0x3F8, (unsigned char)c);
	}
}

static inline uint32_t *get_fb(void)
{
	if (var.screen.FB) {return var.screen.FB;}

	if (var.params && var.params->GPU_Configs.FrameBuffer)
	{
		var.screen.FB = (uint32_t *)(uintptr_t)var.params->GPU_Configs.FrameBuffer;
		return var.screen.FB;
	}

	return NULL;
}

static inline int get_screen_width(void)
{
	if (var.screen.FBWidth > 0) {return var.screen.FBWidth;}
	if (var.params && var.params->GPU_Configs.width > 0) {return (int)var.params->GPU_Configs.width;}
	return 800;
}

static inline int get_screen_height(void)
{
	if (var.screen.FBHeight > 0) {return var.screen.FBHeight;}
	if (var.params && var.params->GPU_Configs.height > 0) {return (int)var.params->GPU_Configs.height;}
	return 600;
}

static inline int get_screen_pitch(void)
{
	if (var.screen.FBPitch > 0) {return var.screen.FBPitch;}
	if (var.params && var.params->GPU_Configs.pitch > 0) {return (int)var.params->GPU_Configs.pitch;}
	return get_screen_width();
}

void NO_print(const char *text, ...) {(void)text;}

/* Fast memory movement for scrolling */
static void *fast_memmove(void *dest, const void *src, size_t n)
{
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;

    if (d == s || n == 0)
        return dest;

    if (d < s)
    {
        while (n >= sizeof(uint64_t) && ((uintptr_t)d % sizeof(uint64_t) == 0) && ((uintptr_t)s % sizeof(uint64_t) == 0))
        {
            *(uint64_t *)d = *(const uint64_t *)s;
            d += sizeof(uint64_t);
            s += sizeof(uint64_t);
            n -= sizeof(uint64_t);
        }
        while (n--)
            *d++ = *s++;
    }
    else
    {
        d += n;
        s += n;
        while (n >= sizeof(uint64_t) && ((uintptr_t)d % sizeof(uint64_t) == 0) && ((uintptr_t)s % sizeof(uint64_t) == 0))
        {
            d -= sizeof(uint64_t);
            s -= sizeof(uint64_t);
            *(uint64_t *)d = *(const uint64_t *)s;
            n -= sizeof(uint64_t);
        }
        while (n--)
            *--d = *--s;
    }

    return dest;
}

/* Clear the screen and reset cursor position */
void clear_screen(void)
{
	for (int pos = 0; pos < var.screen.VBSize; pos++) {
		my.screen.video_buffer_writer(pos, ' ', 0xFF000000, 0xFF000000, 0, 0, 0, 0);
	}
	my.screen.analyse();
	my.screen.convert("all", "0");
}

uint32_t ansi_256_to_argb(uint8_t index) {
    // 0-15 : Les 16 couleurs de base / brillantes
    if (index < 16) {
        const uint32_t base_colors[16] = {
            0xFF000000, 0xFFAA0000, 0xFF00AA00, 0xFFAA5500,
            0xFF0000AA, 0xFFAA00AA, 0xFF00AAAA, 0xFFAAAAAA,
            0xFF555555, 0xFFFF5555, 0xFF55FF55, 0xFFFFFF55,
            0xFF5555FF, 0xFFFF55FF, 0xFF55FFFF, 0xFFFFFFFF
        };
        return base_colors[index];
    }
    
    // 16 à 231 : Le cube 6x6x6
    if (index <= 231) {
        int adjusted = index - 16;
        int b = adjusted % 6;
        int g = (adjusted / 6) % 6;
        int r = adjusted / 36;
        
        // Conversion des indices 0-5 en valeurs de 0 à 255
        // (0 donne 0, les autres s'étalent de 55 à 255)
        const uint8_t channel_map[6] = {0, 95, 135, 175, 215, 255};
        
        uint8_t red = channel_map[r];
        uint8_t green = channel_map[g];
        uint8_t blue = channel_map[b];
        
        return 0xFF000000 | (red << 16) | (green << 8) | blue;
    }
    
    // 232 à 255 : La rampe de gris (24 nuances)
    int gray_level = 8 + (index - 232) * 10;
    return 0xFF000000 | (gray_level << 16) | (gray_level << 8) | gray_level;
}

void print(const char *text, ...)
{
	if (var.cursor.print) {var.cursor.print = 0;}
    va_list inputs;
    va_start(inputs, text);
	uint32_t background_color = 0xFF000000;
	uint32_t font_color = 0xFFFFFFFF;
	uint32_t bold = 0;
	uint32_t italic = 0;
	uint32_t underline = 0;
	uint32_t line = 0;
	int buffer;
	for (int pos = 0; text[pos] != 0x00; pos++)
	{
		if (text[pos] == '%') {
			pos++;
			if (text[pos] == 'c') {
				char c = (char)va_arg(inputs, int); // Warning: If the arg ist short (ex. char) than it isn't not more a char, but a int.
				buffer = var.cursor.position;
				my.screen.video_buffer_writer(var.cursor.position, c, font_color, background_color, bold, italic, underline, line);
				var.cursor.position = buffer + 1;
			} else if (text[pos] == 's') {
				char *string = va_arg(inputs, char *); // Warning: If the arg ist short (ex. char) than it isn't not more a char, but a int.
				my.print.basic(string);
			} else if (text[pos] == 'd') {
				int value = va_arg(inputs, int);
				char buffer[12];
				int bi = 0;
				if (value == 0) {
					my.print.basic("0");
				} else {
					unsigned int unsigned_value;
					if (value < 0) {
						my.print.basic("-");
						unsigned_value = (unsigned int)(-(long long)value);
					} else {
						unsigned_value = (unsigned int)value;
					}

					while (unsigned_value > 0)
					{
						buffer[bi++] = '0' + (unsigned_value % 10);
						unsigned_value /= 10;
					}

					while (bi > 0)
					{
						my.print.basic("%c", buffer[--bi]);
					}
				}
			} else {
				// Gestion Hexadecimal
				my.print.basic("0x");
				int size_modifier = 0; // 0 = int normal, 1 = short (%hx), 2 = char/byte (%hhx)
				if (text[pos] == 'h') {
					size_modifier = 1;
					pos++;
					if (text[pos] == 'h') {
						size_modifier = 2;
						pos++;
					}
				}
				if (text[pos] == 'x' || text[pos] == 'X') {
					unsigned int value = va_arg(inputs, unsigned int);
					// Application du masquage selon le modificateur 'h' ou 'hh'
					if (size_modifier == 1) {
						value &= 0xFFFF; // Tronque à un short
					} else if (size_modifier == 2) {
						value &= 0xFF;   // Tronque à un char / octet
					}
					// Conversion et écriture directe dans le Virtual Buffer (VB)
					const char hex_chars[] = "0123456789ABCDEF";
					char hex_buf[8];
					int idx = 0;
					if (value == 0) {
						buffer = var.cursor.position;
						my.screen.video_buffer_writer(var.cursor.position, '0', font_color, background_color, bold, italic, underline, line);
						var.cursor.position = buffer + 1;
					} else {
						unsigned int temp = value;
						while (temp > 0 && idx < 8) {
							hex_buf[idx++] = hex_chars[temp & 0xF];
							temp >>= 4;
						}
						// Affichage dans le bon sens (les chiffres étaient inversés)
						while (idx > 0) {
							idx--;
							buffer = var.cursor.position;
							my.screen.video_buffer_writer(var.cursor.position, hex_buf[idx], font_color, background_color, bold, italic, underline, line);
							var.cursor.position = buffer + 1;
						}
					}
				}
			}
		} else if (text[pos] == 0x0A || text[pos] == '\n') {
			var.cursor.y += var.screen.caracter_height + 1;
			var.cursor.x = 0;
			my.screen.convert("FB", "VB");
		} else if (text[pos] == '\b' && var.cursor.position != 0) {
			var.cursor.position--;
			buffer = var.cursor.position;
			my.screen.video_buffer_writer(var.cursor.position, ' ', 0x00000000, 0x00000000, 0, 0, 0, 0);
			// my.screen.video_buffer_writer(var.cursor.position++, ' ', 0x00000000, 0x00000000, 0, 0, 0, 0);
			var.cursor.position = buffer;
		} else if (text[pos] == '\033') {
			pos++;
			while (text[pos] != 'm' && text[pos] != 0x00) {
				pos++;
				uint8_t background_buffer = 0x00;
				uint8_t font_buffer = 0x00;
				if (text[pos] == '0') {
					pos++;
				} else if (text[pos] == '3') {
					pos++;
					if ('7' >= text[pos] && text[pos] >= '0') {
						font_buffer = text[pos]-'0';
					} else if (text[pos] == '8') {
						pos++;
						if (text[pos] == ';'){
							pos++;
						}
						if (text[pos] == '5' && text[pos+1] == ';') {
							pos += 2; // jmp the '5' and the ';'
							uint8_t second_buffer = 0;
							
							while (text[pos] >= '0' && text[pos] <= '9') {
								second_buffer = (second_buffer * 10) + (text[pos] - '0');
								pos++;
							}
							font_color = ansi_256_to_argb(second_buffer);
						} else if (text[pos] == '2' && text[pos+1] == ';') {
							pos++;
							uint8_t r = 0;
							uint8_t g = 0;
							uint8_t b = 0;
							while (text[pos] >= '0' && text[pos] <= '9') {
								r = (r * 10) + (text[pos] - '0');
								pos++;
							}
							if (text[pos] == ';'){
								pos++;
							}
							while (text[pos] >= '0' && text[pos] <= '9') {
								g = (g * 10) + (text[pos] - '0');
								pos++;
							}
							if (text[pos] == ';'){
								pos++;
							}
							while (text[pos] >= '0' && text[pos] <= '9') {
								b = (b * 10) + (text[pos] - '0');
								pos++;
							}
							font_color = r*10000 + g*100 + b;
						} else {
							pos--;
						}
					} else if (text[pos] == '9') {
						font_buffer = 0x00000000;
					}
				} else if (text[pos] == '4') {
					pos++;
					if ('7' >= text[pos] && text[pos] >= '0') {
						background_buffer = text[pos]-'0';
					} else if (text[pos] == '8') {
											pos++;
											if (text[pos] == ';'){
												pos++;
											}
											if (text[pos] == '5' && text[pos+1] == ';') {
												pos += 2; // jmp the '5' and the ';'
												uint8_t second_buffer = 0;
												
												while (text[pos] >= '0' && text[pos] <= '9') {
													second_buffer = (second_buffer * 10) + (text[pos] - '0');
													pos++;
												}
												font_color = ansi_256_to_argb(second_buffer);
											} else if (text[pos] == '2' && text[pos+1] == ';') {
												pos++;
												uint8_t r = 0;
												uint8_t g = 0;
												uint8_t b = 0;
												while (text[pos] >= '0' && text[pos] <= '9') {
													r = (r * 10) + (text[pos] - '0');
													pos++;
												}
												if (text[pos] == ';'){
													pos++;
												}
												while (text[pos] >= '0' && text[pos] <= '9') {
													g = (g * 10) + (text[pos] - '0');
													pos++;
												}
												if (text[pos] == ';'){
													pos++;
												}
												while (text[pos] >= '0' && text[pos] <= '9') {
													b = (b * 10) + (text[pos] - '0');
													pos++;
												}
												font_color = 0xFF000000 | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
											} else {
												pos--;
											}
										} else if (text[pos] == '9') {
											font_buffer = 0x00000000;
										}
				} else if (text[pos] == '7') {
					buffer = font_color;
					font_color = background_color; 
					background_color = buffer; 
				} else if (text[pos] == '9') {
					pos++;
					if (text[pos] == '0') {
						font_buffer = 0x08 + text[pos]-'0';
					} else if (text[pos] == '8') {
											pos++;
											if (text[pos] == ';'){
												pos++;
											}
											if (text[pos] == '5' && text[pos+1] == ';') {
												pos += 2; // jmp the '5' and the ';'
												uint8_t second_buffer = 0;
												
												while (text[pos] >= '0' && text[pos] <= '9') {
													second_buffer = (second_buffer * 10) + (text[pos] - '0');
													pos++;
												}
												font_color = ansi_256_to_argb(second_buffer);
											} else if (text[pos] == '2' && text[pos+1] == ';') {
												pos++;
												uint8_t r = 0;
												uint8_t g = 0;
												uint8_t b = 0;
												while (text[pos] >= '0' && text[pos] <= '9') {
													r = (r * 10) + (text[pos] - '0');
													pos++;
												}
												if (text[pos] == ';'){
													pos++;
												}
												while (text[pos] >= '0' && text[pos] <= '9') {
													g = (g * 10) + (text[pos] - '0');
													pos++;
												}
												if (text[pos] == ';'){
													pos++;
												}
												while (text[pos] >= '0' && text[pos] <= '9') {
													b = (b * 10) + (text[pos] - '0');
													pos++;
												}
												font_color = 0xFF000000 | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
											} else {
												pos--;
											}
										} else if (text[pos] == '9') {
											font_buffer = 0x00000000;
										}
				} else if (text[pos] == '1' && text[pos+1] == '0') {
					pos += 2;
					if (text[pos] == '0') {
						background_buffer = 0x08 + text[pos]-'0';
					} else if (text[pos] == '8') {
											pos++;
											if (text[pos] == ';'){
												pos++;
											}
											if (text[pos] == '5' && text[pos+1] == ';') {
												pos += 2; // jmp the '5' and the ';'
												uint8_t second_buffer = 0;
												
												while (text[pos] >= '0' && text[pos] <= '9') {
													second_buffer = (second_buffer * 10) + (text[pos] - '0');
													pos++;
												}
												font_color = ansi_256_to_argb(second_buffer);
											} else if (text[pos] == '2' && text[pos+1] == ';') {
												pos++;
												uint8_t r = 0;
												uint8_t g = 0;
												uint8_t b = 0;
												while (text[pos] >= '0' && text[pos] <= '9') {
													r = (r * 10) + (text[pos] - '0');
													pos++;
												}
												if (text[pos] == ';'){
													pos++;
												}
												while (text[pos] >= '0' && text[pos] <= '9') {
													g = (g * 10) + (text[pos] - '0');
													pos++;
												}
												if (text[pos] == ';'){
													pos++;
												}
												while (text[pos] >= '0' && text[pos] <= '9') {
													b = (b * 10) + (text[pos] - '0');
													pos++;
												}
												font_color = r*10000 + g*100 + b;
											} else {
												pos--;
											}
										} else if (text[pos] == '9') {
											font_buffer = 0x00000000;
										}
				}
				switch(font_buffer)
				{
					case 0x00: font_color = 0xFF000000; break;
					case 0x01: font_color = 0xFFAA0000; break;
					case 0x02: font_color = 0xFF00AA00; break;
					case 0x03: font_color = 0xFFAA5500; break;
					case 0x04: font_color = 0xFF0000AA; break;
					case 0x05: font_color = 0xFFAA00AA; break;
					case 0x06: font_color = 0xFF00AAAA; break;
					case 0x07: font_color = 0xFFAAAAAA; break;
					case 0x08: font_color = 0xFF555555; break;
					case 0x09: font_color = 0xFFFF5555; break;
					case 0x0A: font_color = 0xFF55FF55; break;
					case 0x0B: font_color = 0xFFFFFF55; break;
					case 0x0C: font_color = 0xFF5555FF; break;
					case 0x0D: font_color = 0xFFFF55FF; break;
					case 0x0E: font_color = 0xFF55FFFF; break;
					case 0x0F: font_color = 0xFFFFFFFF; break;
					default: break;
				}
				switch(background_buffer)
				{
					case 0x00: background_color = 0xFF000000; break;
					case 0x01: background_color = 0xFFAA0000; break;
					case 0x02: background_color = 0xFF00AA00; break;
					case 0x03: background_color = 0xFFAA5500; break;
					case 0x04: background_color = 0xFF0000AA; break;
					case 0x05: background_color = 0xFFAA00AA; break;
					case 0x06: background_color = 0xFF00AAAA; break;
					case 0x07: background_color = 0xFFAAAAAA; break;
					case 0x08: background_color = 0xFF555555; break;
					case 0x09: background_color = 0xFFFF5555; break;
					case 0x0A: background_color = 0xFF55FF55; break;
					case 0x0B: background_color = 0xFFFFFF55; break;
					case 0x0C: background_color = 0xFF5555FF; break;
					case 0x0D: background_color = 0xFFFF55FF; break;
					case 0x0E: background_color = 0xFF55FFFF; break;
					case 0x0F: background_color = 0xFFFFFFFF; break;
					default: break;
				}
				if (text[pos] == ';') {
					pos++;
				}
				if (text[pos] == '[') {
					pos++;
				}
			}
		} else if (text[pos] == '\t') {
			var.cursor.position = pos;
			my.screen.video_buffer_writer(var.cursor.position, ' ', 0x00000000, 0x00000000, 0, 0, 0, 0);
			var.cursor.position++;
			my.screen.video_buffer_writer(var.cursor.position, ' ', 0x00000000, 0x00000000, 0, 0, 0, 0);
			var.cursor.position++;
			my.screen.video_buffer_writer(var.cursor.position, ' ', 0x00000000, 0x00000000, 0, 0, 0, 0);
			var.cursor.position++;
			my.screen.video_buffer_writer(var.cursor.position, ' ', 0x00000000, 0x00000000, 0, 0, 0, 0);
			var.cursor.position++;
			// continue;
		} else {
			my.screen.video_buffer_writer(var.cursor.position, text[pos], font_color, background_color, bold, italic, underline, line);
			var.cursor.position++;
		}
	}
	buffer = var.cursor.position;
	my.screen.analyse();
    va_end(inputs);
	var.cursor.position = buffer;
	my.screen.convert("VB", "FB");
}

void print_outb(const char *text, ...)
{
    va_list inputs;
    va_start(inputs, text);
	for (int pos = 0; text[pos] != 0x00; pos++)
	{
		if (text[pos] == '%') {
			pos++;
			if (text[pos] == 'c') {
				char c = (char)va_arg(inputs, int); // Warning: If the arg ist short (ex. char) than it isn't not more a char, but a int.
				my.outb(0x3F8, c);
			} else if (text[pos] == 's') {
				char *string = va_arg(inputs, char *); // Warning: If the arg ist short (ex. char) than it isn't not more a char, but a int.
				my.print.outb(string);
			} else if (text[pos] == 'd') {
				int value = va_arg(inputs, int);
				char buffer[12];
				int bi = 0;
				if (value == 0) {
					my.outb(0x3F8, '0');
				} else {
					unsigned int unsigned_value;
					if (value < 0) {
						my.outb(0x3F8, '-');
						unsigned_value = (unsigned int)(-(long long)value);
					} else {
						unsigned_value = (unsigned int)value;
					}
					while (unsigned_value > 0)
					{
						buffer[bi++] = '0' + (unsigned_value % 10);
						unsigned_value /= 10;
					}
					while (bi > 0)
					{
						my.print.outb("%c", buffer[--bi]);
					}
				}
			}
		} else {
			my.outb(0x3F8, text[pos]);
		}
	}
    va_end(inputs);
}


