#include <stddef.h>

extern "C" void *__cdecl malloc(size_t size);

// FUNCTION: 0x009FF140
void *__cdecl jpeg_get_small(void *cinfo, size_t size)
{
    return malloc(size);
}
