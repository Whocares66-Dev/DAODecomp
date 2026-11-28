#include "GraphicsStructures/Array.h"
#include "Math/PointUA4f.h"
#include <string.h>

// FUNCTION: 0x00A5A140
template <>
GraphicsStructures::Array<Math::PointUA4f> &GraphicsStructures::Array<Math::PointUA4f>::operator=(const Array &other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0)
    {
        delete[] data;
    }
    data = new Math::PointUA4f[other.capacity];
    memcpy((void *)data, other.data, size << 4);
    return *this;
}
