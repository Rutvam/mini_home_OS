#include "../function.h"

int strcmp(const char *first_string, const char *second_string)
{
	while (*first_string && *second_string && *first_string == *second_string)
	{
		first_string++;
		second_string++;
	}
	return (unsigned char)*first_string - (unsigned char)*second_string;
}