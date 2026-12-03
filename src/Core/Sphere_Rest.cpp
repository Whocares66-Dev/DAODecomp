#include "Math/Sphere.h"

#define centerX this->center.x
#define centerY this->center.y
#define centerZ this->center.z

// From src/Core/0x00559FF0_Math_Sphere_Sphere.cpp
// FUNCTION: 0x00451C70 Math::Sphere::~Sphere
// FUNCTION: 0x00451C80 Math::Sphere::`scalar deleting destructor'
// FUNCTION: 0x00559FF0
Math::Sphere::Sphere(const void *center, const void *radius) : center()
{
    const float *c = (const float *)center;
    const float *r = (const float *)radius;
    centerX = c[0];
    centerY = c[1];
    centerZ = c[2];
    this->radius = *r;
}
