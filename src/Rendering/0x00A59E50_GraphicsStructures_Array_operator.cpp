#include "Math/Vector3f.h"
#include "GraphicsStructures/Array.h"
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int count);


namespace GraphicsStructures {


// FUNCTION: 0x00A59E50
template <>
Array<Vector3f>& Array<Vector3f>::operator=(const Array<Vector3f>& other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0) {
        ::operator delete(data);
    }
    Vector3f* p = new Vector3f[other.capacity];
    data = p;
    memcpy(p, other.data, size << 4);
    return *this;
}
}
