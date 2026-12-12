#include "PCH/CorePCH.h"
#include "Math/Sphere.h"
#include "Math/Matrix4x4f.h"
#include "Gff4/TemplateView.h"

// FUNCTION: 0x004D4F40
Math::Sphere::Sphere() : center(0.0f, 0.0f, 0.0f)
{
    radius = 1.0f;
    center.v = Math::Vector4f(0.0f, 0.0f, 0.0f).v;
}

// FUNCTION: 0x004D4F80
void Math::Sphere::SetCenterRadius(const void *centerRadius)
{
    const float *p = static_cast<const float *>(centerRadius);
    center.x = p[0];
    center.y = p[1];
    center.z = p[2];
    radius = p[3];
}

// FUNCTION: 0x004D4FA0
void Math::Sphere::Set(const __m128 *c, const float *r)
{
    radius = *r;
    center.v = *c;
}

// FUNCTION: 0x004D4FC0
Math::Sphere &Math::Sphere::operator=(const Sphere &other)
{
    if (&other != this)
    {
        radius = other.radius;
        center.v = other.center.v;
    }
    return *this;
}

// FUNCTION: 0x004D4FF0
void Math::Sphere::TransformPositionInPlace(const Matrix4x4f &matrix)
{
    Math::Vector4f v(center.x, center.y, center.z, 1.0f);
    Math::Vector4f out;
    Math::Vector4f *r = Math::Matrix4x4f::MultiplyVector4(&out, matrix, v);
    Math::Vector4f res;
    res.x = r->x;
    res.y = r->y;
    res.z = r->z;
    res.w = r->w;
    res.NormalizeW();
    center.v = res.v;
}

// FUNCTION: 0x004D5070
Gff4::TemplateView *Gff4::TemplateView::Init(char *base, unsigned int size, TemplateRecord *recordAddress,
                                             Field *fieldsAddress)
{
    imageBase = base;
    imageSize = size;
    record = recordAddress;
    fields = fieldsAddress;
    if (base && size && recordAddress && fieldsAddress)
    {
        void *end = base + size;
        void *start = base;
        if (recordAddress <= end && recordAddress > start && fieldsAddress <= end && fieldsAddress > start)
            return this;
    }
    imageBase = 0;
    imageSize = 0;
    record = 0;
    fields = 0;
    return this;
}
