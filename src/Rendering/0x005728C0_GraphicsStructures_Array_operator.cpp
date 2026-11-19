void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count) throw();

namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    Vector4f();
};
}

namespace GraphicsStructures {
class Array {
public:
    void* operator=(void* src);
private:
    Math::Vector4f* data;
    unsigned int size;
    unsigned int capacity;
};
}

// FUNCTION: 0x005728C0
void* GraphicsStructures::Array::operator=(void* src)
{
    Array* s = (Array*)src;
    size = s->size;
    capacity = s->capacity;
    if (data != 0) {
        operator_delete(data);
    }
    memcpy(data = new Math::Vector4f[s->capacity], s->data, size << 4);
    return this;
}
