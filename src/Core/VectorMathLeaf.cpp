// The original translation unit of the object 0x004D4DD0..0x004D4F40, split from VectorMath.cpp
// because 0x004D4D40 (operator<<) ends Pass 14 of the preceding object.

#include "PCH/CorePCH.h"
#include "Math/Float4.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <string.h>

// FUNCTION: 0x004D4DD0
Math::VectorUA4f::VectorUA4f(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_)
{
}

// FUNCTION: 0x004D4DF0
void Math::VectorUA4f::Set(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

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

// FUNCTION: 0x004D4E50
const Math::VectorUA4f &__cdecl Math::VectorUA4f::Zero()
{
    static VectorUA4f s_vector(0.0f, 0.0f, 0.0f, 0.0f);
    return s_vector;
}

Math::Float4::Float4(const Float4 &other)
{
    memcpy(this, &other, sizeof(*this));
}

// Folded at 0x00933D70 with the body annotated in VectorMath.cpp (address library folds row): Math::Float4::operator=
Math::Float4 &Math::Float4::operator=(const Float4 &other)
{
    memcpy(this, &other, sizeof(*this));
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

template <class V> static inline bool EqualXYZ(const V *a, const V *b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

static inline bool EqualXYZ(const float *a, const float *b)
{
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

// FUNCTION: 0x004D4EB0
template <class V> bool Vector3::Equals(const V *left, const V *right)
{
    return EqualXYZ(left, right);
}

template bool Vector3::Equals(const Vector3 *, const Vector3 *);
template bool Vector3::Equals(const float *, const float *);
template bool Vector3::Equals(const Vector3f *, const Vector3f *);
template bool Vector3::Equals(const Math::Vector4f *, const Math::Vector4f *);

// FUNCTION: 0x004D4EF0
template <class V> bool Vector3::NotEquals(const V *a, const V *b)
{
    return !Equals(a, b);
}

template bool Vector3::NotEquals(const Vector3 *, const Vector3 *);
template bool Vector3::NotEquals(const Vector3f *, const Vector3f *);
template bool Vector3::NotEquals(const Math::Vector4f *, const Math::Vector4f *);

// FUNCTION: 0x004D4F10
const Vector3 &Vector3::Zero()
{
    static Vector3 s_vector(0.0f, 0.0f, 0.0f);
    return s_vector;
}
