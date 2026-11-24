void __cdecl operator delete(void*) throw();
#include <xmmintrin.h>


namespace Math {
class __declspec(align(16)) Vector3 {
public:
    Vector3();
    float x, y, z, w;
};
}

namespace GraphicsStructures {
class Array {
public:
    void SetCapacity(unsigned int count);
    Math::Vector3* data;
    unsigned int size;
    unsigned int capacity;
};
}

// FUNCTION: 0x0053F150
void GraphicsStructures::Array::SetCapacity(unsigned int count)
{
    Math::Vector3* p = data;
    capacity = count;
    data = new Math::Vector3[count];
    for (unsigned int i = 0; i < size; ++i) {
        *(__m128*)&data[i] = *(__m128*)&p[i];
    }
    if (p != 0) {
        ::operator delete(p);
    }
}
