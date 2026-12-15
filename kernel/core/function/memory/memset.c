#include <stddef.h>
#include <stdint.h>
#include "../function.h"

void *memset(void *ptr, int value, size_t num)
{
    unsigned char *p = ptr;
    unsigned char byte = (unsigned char)value;

    uint64_t val64 = (uint64_t)byte;
    val64 |= val64 << 8;
    val64 |= val64 << 16;
    val64 |= val64 << 32;

    while (num >= sizeof(uint64_t) && ((uintptr_t)p % sizeof(uint64_t) == 0))
    {
        *(uint64_t *)p = val64;
        p += sizeof(uint64_t);
        num -= sizeof(uint64_t);
    }

    while (num--)
        *p++ = byte;

    return ptr;
}