#include "../function.h"
#include "../../../data/global_value.h"

void clear(void)
{
	for (int pos = 0; pos < var.screen.VBSize; pos++) {
		video_buffer_writer(pos, ' ', 0xFF000000, 0xFF000000, 0, 0, 0, 0);
	}
	screen_analyze();
	convert_cursor("all", "0");
}