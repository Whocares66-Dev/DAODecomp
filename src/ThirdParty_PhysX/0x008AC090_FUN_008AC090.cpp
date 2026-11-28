#include <stdlib.h>

struct PxArrayBuf
{
    int unk0;
    void *data;
    int size;
    int capacity;
    void Release();
};

// Frees the buffer at +4 and zeroes the pointer, size and capacity.
// FUNCTION: 0x008AC090
void PxArrayBuf::Release()
{
    if (data)
    {
        free(data);
    }
    data = 0;
    size = 0;
    capacity = 0;
}
