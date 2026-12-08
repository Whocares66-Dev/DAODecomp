// The original translation unit of the object 0x004D4DD0..0x004D4F40, split from VectorMath.cpp
// because 0x004D4D40 (operator<<) ends Pass 14 of the preceding object.

#include "PCH/CorePCH.h"
#include "Math/Float4.h"
#include "Math/Vector3.h"
#include "Math/VectorUA4f.h"

// From src/Core/0x004D4DD0_Math_VectorUA4f_VectorUA4f.cpp
// FUNCTION: 0x004D4DD0
Math::VectorUA4f::VectorUA4f(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

// folded in the exe with Math::VectorUA4f::VectorUA4f (0x004D4DD0)
__declspec(noinline) Math::Float4::Float4(float x_, float y_, float z_, float w_)
{
    x = x_;
    y = y_;
    z = z_;
    w = w_;
}

// From src/Core/0x004D4DF0_Math_VectorUA4f_Set.cpp
// FUNCTION: 0x004D4DF0
void Math::VectorUA4f::Set(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

// From src/Core/0x004D4E10_Math_Vector4f_DivideByW.cpp
// FUNCTION: 0x004D4E10
Math::VectorUA4f *Math::VectorUA4f::DivideByW()
{
    if (w != 0.0f)
    {
        float r = 1.0f / w;
        x = r * x;
        y = y * r;
        z = r * z;
        w = 1.0f;
    }
    return this;
}

inline Math::Float4 MakeZero() throw()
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

// Folded at 0x00933D70 with the body annotated in VectorMath.cpp (address library folds row): Math::Float4::operator=
Math::Float4 &Math::Float4::operator=(const Float4 &other)
{
    const int *p = (const int *)&other;
    *(int *)&x = p[0];
    *(int *)&y = p[1];
    *(int *)&z = p[2];
    *(int *)&w = p[3];
    return *this;
}

// FUNCTION: 0x004D4E90
Math::VectorUA4f *Math::VectorUA4f::SetFromVector3W(const float *xyz, float w)
{
    x = xyz[0];
    y = xyz[1];
    z = xyz[2];
    this->w = w;
    return this;
}

// FUNCTION: 0x004D4EB0
bool Vector3::Equals(const Vector3 *a, const Vector3 *b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

// From src/Core/0x004D4EF0_Vector3_NotEquals.cpp
// FUNCTION: 0x004D4EF0
bool Vector3::NotEquals(const Vector3 *a, const Vector3 *b)
{
    return !Equals(a, b);
}

// FUNCTION: 0x004D4F10
const Vector3 &Vector3::Zero()
{
    static Vector3 s_vector(0.0f, 0.0f, 0.0f);
    return s_vector;
}
