#include <stddef.h>
#include <stdint.h>
#include "../function.h"

void *memcpy(void *dest, const void *src, size_t num)
{
    unsigned char *d = dest;
    const unsigned char *s = src;

    while (num >= sizeof(uint64_t) && ((uintptr_t)d % sizeof(uint64_t) == 0) && ((uintptr_t)s % sizeof(uint64_t) == 0))
    {
        *(uint64_t *)d = *(const uint64_t *)s;
        d += sizeof(uint64_t);
        s += sizeof(uint64_t);
        num -= sizeof(uint64_t);
    }

    while (num--)
        *d++ = *s++;

    return dest;
}