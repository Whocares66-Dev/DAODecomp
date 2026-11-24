#include "Math/Vector4f.h"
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
Array<Math::Vector4f>& Array<Math::Vector4f>::operator=(const Array<Math::Vector4f>& other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0) {
        ::operator delete(data);
    }
    Math::Vector4f* p = new Math::Vector4f[other.capacity];
    data = p;
    memcpy(p, other.data, size << 4);
    return *this;
}
}
