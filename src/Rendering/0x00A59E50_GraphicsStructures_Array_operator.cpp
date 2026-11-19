void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f();
};
}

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
        operator_delete(data);
    }
    Math::Vector4f* p = new Math::Vector4f[other.capacity];
    data = p;
    memcpy(p, other.data, size << 4);
    return *this;
}
}
