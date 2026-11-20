void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p) throw();

namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f();
};
}

namespace GraphicsStructures {
template<class T>
class Array {
public:
    void SetCapacity(unsigned int capacity);
    T* data;
    unsigned int size;
    unsigned int capacity;
};
}

// FUNCTION: 0x00572980
template<class T>
void GraphicsStructures::Array<T>::SetCapacity(unsigned int capacity)
{
    T* old = data;
    this->capacity = capacity;
    data = new T[capacity];
    for (unsigned int i = 0; i < size; ++i) {
        T* d = &data[i];
        T* s = &old[i];
        if (d != s) {
            *d = *s;
        }
    }
    if (old != 0) {
        operator_delete(old);
    }
}

void instantiate_SetCapacity(GraphicsStructures::Array<Math::Vector4f>* a)
{
    a->SetCapacity(0);
}

