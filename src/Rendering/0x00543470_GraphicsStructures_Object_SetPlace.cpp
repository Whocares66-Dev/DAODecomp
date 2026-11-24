#include <xmmintrin.h>
#include "GraphicsStructures/Object.h"
#include "Physics/PhysicsObject.h"

// the point divided by w (1 when w is 0); w of the result is left as it is
static __forceinline void Homog(const float* v, float* out)
{
    float inv = (v[3] != 0.0f) ? 1.0f / v[3] : 1.0f;
    out[0] = inv * v[0];
    out[1] = v[1] * inv;
    out[2] = inv * v[2];
}

// FUNCTION: 0x00543470
void GraphicsStructures::Object::SetPlace(const Math::Vector4f* src)
{
    place = *src;
    placeChanged = true;
    transformsPending = true;
    if (physicsObject != 0) {
        __declspec(align(16)) float t[3];
        Homog(&lastPlace.x, t);
        __declspec(align(16)) float u[3];
        Homog(&src->x, u);
        _mm_store_ps(t, _mm_sub_ps(_mm_load_ps(u), _mm_load_ps(t)));
        Physics::PhysicsObject* phys = physicsObject;
        phys->SetPosition(t);
    }
    lastPlace = place;
}
