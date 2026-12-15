#include "../data/global_value.h"
#include "../core/function/function.h"

int free_alloc(void)
{
	kfree(var.screen.VB.character);
	kfree(var.screen.VB.fg_color);
	kfree(var.screen.VB.bg_color);
	kfree(var.screen.VB.bold);
	kfree(var.screen.VB.italic);
	kfree(var.screen.VB.underline);
	kfree(var.screen.VB.line);
	return 0;
}

void main_shutdown (void)
{
	clear();
	var.cursor.position = 0;
	print("[ ... ] exec shutdown\n");
	print("[ ... ] free memory allocation\n");
	if (free_alloc())
	{
		return;
	}
	printo("Every memory allocation is free\n\r");
	clear();
	return;
}
