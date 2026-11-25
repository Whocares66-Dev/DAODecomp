void __cdecl operator delete(void*) throw();

#include "Math/Point4f.h"

#include "GraphicsStructures/Array.h"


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
        ::operator delete(old);
    }
}

void instantiate_SetCapacity(GraphicsStructures::Array<Math::Point4f>* a)
{
    a->SetCapacity(0);
}

