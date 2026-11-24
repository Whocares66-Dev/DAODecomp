#include "../../include/Math/Sphere.h"

// From src/Core/0x00451C70_Math_Sphere_Sphere.cpp
// FUNCTION: 0x00451C70
Math::Sphere::~Sphere() {}

// From src/Core/0x004D4F40_Math_Sphere_Sphere.cpp
// FUNCTION: 0x004D4F40
Math::Sphere::Sphere() : center(0.0f, 0.0f, 0.0f)
{
    radius = 1.0f;
    Math::Vector4f t(0.0f, 0.0f, 0.0f);
    _mm_store_ps(&center.x, _mm_load_ps(&t.x));
}

#define centerX this->center.x
#define centerY this->center.y
#define centerZ this->center.z

// From src/Core/0x004D4F80_Math_Sphere_SetCenterRadius.cpp
// FUNCTION: 0x004D4F80
void Math::Sphere::SetCenterRadius(const void* centerRadius)
{
    const float* p = (const float*)centerRadius;
    centerX = p[0];
    centerY = p[1];
    centerZ = p[2];
    radius = p[3];
}

// From src/Core/0x004D4FA0_Math_Sphere_Set.cpp
// FUNCTION: 0x004D4FA0
void Math::Sphere::Set(const __m128* c, const float* r) {
    radius = *r;
    _mm_store_ps(&center.x, *c);
}

// From src/Core/0x004D4FC0_Math_Sphere_operator.cpp
// FUNCTION: 0x004D4FC0
Math::Sphere& Math::Sphere::operator=(const Sphere& other)
{
    if (&other != this) {
        radius = other.radius;
        _mm_store_ps(&center.x, _mm_load_ps(&other.center.x));
    }
    return *this;
}

// From src/Core/0x00559FF0_Math_Sphere_Sphere.cpp
// FUNCTION: 0x00559FF0
Math::Sphere::Sphere(const void* center, const void* radius) : center()
{
    const float* c = (const float*)center;
    const float* r = (const float*)radius;
    centerX = c[0];
    centerY = c[1];
    centerZ = c[2];
    this->radius = *r;
}





