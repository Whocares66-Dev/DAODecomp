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
    const int *p = (const int *)&other;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
}

Math::Float4 &Math::Float4::operator=(const Float4 &other)
{
    const int *p = (const int *)&other;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
    return *this;
}

// folded in the exe with Math::VectorUA4f::VectorUA4f (0x004D4DD0)
__declspec(noinline) Math::Float4::Float4(float x_, float y_, float z_, float w_)
{
    x = x_;
    y = y_;
    z = z_;
    w = w_;
}
