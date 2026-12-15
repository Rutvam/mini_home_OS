#include <stdint.h>
#include "../function.h"
#include "../../../data/global_value.h"

void screen_analyze(void)
{
	int clone_cursor_position = var.cursor.position;
	int clone_cursor_y = var.cursor.y;
	int clone_cursor_x = var.cursor.x;
	int chars_per_line = var.screen.VBWidth;
	// 1. CURSEUR VB : Voyage dans le Virtual Buffer
	for (clone_cursor_position = 0; clone_cursor_position < var.screen.VBSize; clone_cursor_position++)
	{
		// Données du caractère courant dans VB
		uint8_t char_code = var.screen.VB.character[clone_cursor_position];
		uint32_t fg_color = var.screen.VB.fg_color[clone_cursor_position];
		uint32_t bg_color = var.screen.VB.bg_color[clone_cursor_position];
		uint8_t bold      = var.screen.VB.bold[clone_cursor_position];
		uint8_t italic    = var.screen.VB.italic[clone_cursor_position];
		uint8_t underline = var.screen.VB.underline[clone_cursor_position];
		uint8_t line      = var.screen.VB.line[clone_cursor_position];
		// Calcul de la position de départ (coin haut-gauche) du caractère dans le Framebuffer
		int char_index = clone_cursor_position;
		int start_fb_x = (char_index % chars_per_line) * var.screen.caracter_width;
		int start_fb_y = (char_index / chars_per_line) * var.screen.caracter_height;
		// 2. CURSEUR POLICE (y, x) : Voyage dans la matrice du glyphe
		for (int font_y = 0; font_y < var.screen.caracter_height; font_y++)
		{
			for (int font_x = 0; font_x < var.screen.caracter_width; font_x++)
			{
				// 3. CURSEUR FB (x, y) : Voyage dans la mémoire vidéo écran
				clone_cursor_x = start_fb_x + font_x;
				clone_cursor_y = start_fb_y + font_y;
				int fb_index = clone_cursor_y * var.screen.FBWidth + clone_cursor_x;
				// Détermination de la couleur cible
				uint32_t target_color = var.screen.police[char_code][font_y][font_x] ? fg_color : bg_color;
				// Écriture sélective dans le FB
				if (var.screen.FB[fb_index] != target_color) {
				    var.screen.FB[fb_index] = target_color;
				}
			}
		}

		if (bold)
		{
			for (int font_y = 0; font_y < var.screen.caracter_height; font_y++)
			{
				for (int font_x = 0; font_x < var.screen.caracter_width; font_x++)
				{
					// 3. CURSEUR FB (x, y) : Voyage dans la mémoire vidéo écran
					clone_cursor_x = start_fb_x + font_x;
					clone_cursor_y = start_fb_y + font_y;
					int fb_index = clone_cursor_y * var.screen.FBWidth + clone_cursor_x;
					// Détermination de la couleur cible
					uint32_t target_color = var.screen.police[char_code][font_y][font_x] ? fg_color : bg_color;
					// Écriture sélective dans le FB
					if (var.screen.FB[fb_index] != target_color) {
					    var.screen.FB[fb_index] = target_color;
					}
				}
			}
		}

		if (underline)
		{
			int font_y = 9;
			for (int n = 0; (n+1)*var.screen.caracter_width >= var.screen.FBHeight; n++)
			{
				for (int font_x = 0; font_x < var.screen.caracter_width; font_x++)
				{
					var.cursor.y = font_y + var.screen.caracter_height * n;
					var.cursor.x = var.cursor.position * var.screen.caracter_width + font_x;
					var.screen.FB[var.cursor.y * var.screen.FBWidth + var.cursor.x] = fg_color;
				}
			}
		}

		if (line)
		{
			int font_y = 6;
			for (int n = 0; (n+1)*var.screen.caracter_width >= var.screen.FBHeight; n++)
			{
				for (int font_x = 0; font_x < var.screen.caracter_width; font_x++)
				{
					var.cursor.y = font_y + var.screen.caracter_height * n;
					var.cursor.x = var.cursor.position * var.screen.caracter_width + font_x;
					var.screen.FB[var.cursor.y * var.screen.FBWidth + var.cursor.x] = fg_color;
				}
			}
		}
	}
}
