#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    static void* Zero();
};
}

__forceinline Math::VectorUA4f MakeZeroVector() throw()
{
    return Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: 0x004D4E50
void* Math::Vector4f::Zero()
{
    static Math::VectorUA4f s_vector2 = MakeZeroVector();
    return &s_vector2;
}
