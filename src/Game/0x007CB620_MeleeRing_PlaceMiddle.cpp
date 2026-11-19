#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    Vector4f* Add(void* result, void* other);
};
}

namespace ECBase {
template <class T>
struct ECStaticArray {
    static T s_default;
};
}

class Vector3 {
public:
    static void* DivideScalar(void* out, void* v, float s);
};

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

class MeleeRing {
public:
    char pad0[0x40];
    Math::Vector4f** cornerData;
    int cornerCount;
    void* PlaceMiddle(void* param_1, unsigned int* param_2);
};

// FUNCTION: 0x007CB620
void* MeleeRing::PlaceMiddle(void* param_1, unsigned int* param_2)
{
    Vec4f a, b, r;
    Math::Vector4f** pp;
    if (*param_2 >= (unsigned int)cornerCount)
        pp = (Math::Vector4f**)&ECBase::ECStaticArray<Math::Vector4f*>::s_default;
    else
        pp = cornerData + *param_2;
    (*pp)->Add(&a, this);

    unsigned int i1 = param_2[1];
    if (i1 >= (unsigned int)cornerCount)
        pp = (Math::Vector4f**)&ECBase::ECStaticArray<Math::Vector4f*>::s_default;
    else
        pp = cornerData + i1;
    (*pp)->Add(&b, this);

    *(__m128*)&r = _mm_add_ps(*(__m128*)&a, *(__m128*)&b);
    Vector3::DivideScalar(param_1, &r, 2.0f);
    return param_1;
}
