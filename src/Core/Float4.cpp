#include <Math/Float4.h>

__forceinline Math::Float4 MakeZero() throw()
{
    return Math::Float4(0.0f, 0.0f, 0.0f, 0.0f);
}

// From src/Core/0x004D4E50_Math_Vector4f_Zero.cpp
// FUNCTION: 0x004D4E50
const Math::Float4 *__cdecl Math::Float4::Zero()
{
    static Math::Float4 s_vector = MakeZero();
    return &s_vector;
}

Math::Float4::Float4(const Float4 &other)
{
    *this = other;
}
