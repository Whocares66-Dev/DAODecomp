#include "GraphicsStructures/ByteBuffer.h"
#include <string.h>

// FUNCTION: 0x0057CBE0
GraphicsStructures::ByteBuffer::ByteBuffer(size_t size)
{
    data = 0;
    count = size;
    if (size > 0)
    {
        void *p = ::operator new(size);
        if (p != 0)
        {
            memset(p, 0, size);
        }
        else
        {
            p = 0;
        }
        data = p;
    }
}
