#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
template<class T> class Array {
public:
    T* data;
    unsigned int size;
    unsigned int capacity;
    void SetCapacity(unsigned int n);
    void PushBack(void* value);
};
}

// FUNCTION: 0x00572830
void GraphicsStructures::Array<Math::Vector4f>::PushBack(void* value)
{
    if (size == capacity) {
        unsigned int cap = capacity;
        double d;
        if (cap != 0) {
            float f = (float)cap;
            d = f * 1.414f;
        } else {
            d = 16.0;
        }
        SetCapacity((unsigned int)d);
    }
    Math::Vector4f* p = data + size;
    size = size + 1;
    *(__m128*)p = *(__m128*)value;
}
