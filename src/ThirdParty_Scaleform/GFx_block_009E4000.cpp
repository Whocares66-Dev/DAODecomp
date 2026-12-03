#include "GMemory.h"
#include <stddef.h>
#include <string.h>

struct GFxByteBufferCopy
{
    unsigned int count;
    unsigned int size;
    void *data;
    GFxByteBufferCopy &operator=(const GFxByteBufferCopy &other);
};

// From src/ThirdParty_Scaleform/0x009E48F0_FUN_009E48F0.cpp
// FUNCTION: 0x009E48F0
GFxByteBufferCopy &GFxByteBufferCopy::operator=(const GFxByteBufferCopy &other)
{
    count = other.count;
    size = other.size;
    data = size ? GMemory::Alloc(size) : 0;
    if (count != 0)
        memcpy(data, other.data, count);
    return *this;
}
