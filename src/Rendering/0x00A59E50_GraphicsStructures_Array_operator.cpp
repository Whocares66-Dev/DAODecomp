#include "Math/Vector3f.h"
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int count);


namespace GraphicsStructures {
template <class T>
class Array {
public:
    T* data;
    unsigned int size;
    unsigned int capacity;
    Array& operator=(const Array& other);
};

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
