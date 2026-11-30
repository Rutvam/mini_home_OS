#include <stdint.h>
#include "../data/global_value.h"
#include "../function/function.h"

char memory[300] = {0x00};

void erase_memory(void)
{
	for (int i = 0; i < 300; i++)
	{
		memory[i] = 0;
	}
}

int main_shell ()
{
	my.print.basic("MHOS shell");
	while (1);
}
