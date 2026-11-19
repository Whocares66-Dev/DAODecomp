extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int count);
void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f();
    ~Vector4f() {}
};
}

namespace GraphicsStructures {
class Array {
public:
    Math::Vector4f* data;
    unsigned int size;
    unsigned int capacity;
    void* operator=(void* other);
};
}

// FUNCTION: 0x00A5A140
void* GraphicsStructures::Array::operator=(void* other)
{
    Array* src = (Array*)other;
    size = src->size;
    capacity = src->capacity;
    if (data != 0) {
        delete[] data;
    }
    data = new Math::Vector4f[src->capacity];
    memcpy(data, src->data, size << 4);
    return this;
}
