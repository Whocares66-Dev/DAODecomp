namespace Math {
struct Vector4f { float x, y, z, w; };
}

namespace GraphicsStructures {
template<class T> class Array {
public:
    Array();
    ~Array();
    void* operator=(void* src);
    void SetCapacity(unsigned int n);
    T* data;
    unsigned int size;
    unsigned int capacity;
};

// FUNCTION: 0x005735F0
template<class T> void Array<T>::SetCapacity(unsigned int n)
{
    T* old = data;
    capacity = n;
    data = new T[n];
    for (unsigned int i = 0; i < size; ++i) {
        data[i].operator=(&old[i]);
    }
    if (old != 0) {
        delete[] old;
    }
}
}

void f()
{
    GraphicsStructures::Array<GraphicsStructures::Array<Math::Vector4f> > a;
    a.SetCapacity(1);
}
