#include "GraphicsStructures/SpawnVolumeCylinder.h"
#include "Quaternion.h"
#include <new>

namespace GraphicsStructures {
struct Elem3 {
    float a, b, c;
};

class Array {
public:
    void SetCapacity(unsigned int n);
private:
    Elem3* data;
    unsigned int count;
    unsigned int capacity;
};
}

extern unsigned g_randomState;

struct __declspec(align(16)) AlignedVector3 : Vector3 {};

static __forceinline void Cross(Vector3& result, float leftZ, float leftY, float leftX, const Vector3& right)
{
    result.x = leftY * right.z - leftZ * right.y;
    result.y = leftZ * right.x - leftX * right.z;
    result.z = leftX * right.y - leftY * right.x;
}

namespace GraphicsStructures {
class SpriteParticle {
public:
    char pad0[0x20];
    float age, inverseLife;
    float GetPercentLifeElapsed();
};
}

// From src/Rendering/0x0053E0C0_GraphicsStructures_Array_SetCapacity.cpp
// FUNCTION: 0x0053E0C0
void GraphicsStructures::Array::SetCapacity(unsigned int n)
{
    Elem3* old = data;
    capacity = n;
    data = new Elem3[n];
    for (unsigned int i = 0; i < count; ++i) {
        Elem3* d = &data[i];
        Elem3* s = &old[i];
        d->a = s->a;
        d->b = s->b;
        d->c = s->c;
    }
    if (old != 0) {
        ::operator delete(old);
    }
}

// From src/Rendering/0x0053E540_GraphicsStructures_SpawnVolumeCylinder_Sample.cpp
// FUNCTION: 0x0053E540
void GraphicsStructures::SpawnVolumeCylinder::Sample(Vector3* outPosition, Vector3* outNormal, bool within, bool invertNormals, bool normalsAsDirection)
{
    unsigned state = g_randomState * 0x343fd + 0x269ec3;
    float radialDistance = this->unk04;
    float signedFraction = (float)((double)(float)(int)(state >> 16 & 0x7fff) * 6.103701889514923e-05 - 1.0);
    float axialDistance = signedFraction * this->unk08 * 0.5;
    if (within) {
        state = state * 0x343fd + 0x269ec3;
        float fraction = (float)((double)(int)(state >> 16 & 0x7fff) * 3.0518509447574615e-05);
        radialDistance *= fraction;
    }
    g_randomState = state * 0x343fd + 0x269ec3;
    float angleFraction = (float)(int)(g_randomState >> 16 & 0x7fff) * 3.0518509447574615e-05;
    float angle = (float)((angleFraction + angleFraction) * 3.1415927410125732);
    const Vector3& unitZ = *Vector3::UnitZ();
    const Vector3& cylinderAxis = *reinterpret_cast<const Vector3*>(&this->unk10);
    AlignedVector3 cross;
    Cross(cross, unitZ.z, unitZ.y, unitZ.x, cylinderAxis);
    AlignedVector3 tangent;
    Vector3::Normalized(&tangent, &cross);
    Quaternion& rotation = *new (&cross) Quaternion;
    rotation.FromAxisAngle(&cylinderAxis.x, angle);

    AlignedVector3 rotatedTangent;
    Vector3* direction = Quaternion::RotateVector(&rotatedTangent, &rotation, &tangent);

    AlignedVector3 unitDirection;
    *(__m128*)outNormal = *(__m128*)Vector3::Normalized(&unitDirection, direction);

    AlignedVector3 radial, axial;
    const Vector3* normal = outNormal;
    radial.x = radialDistance * normal->x;
    const float normalY = normal->y;
    const float scale = radialDistance;
    radial.y = normalY * scale;
    radial.z = scale * normal->z;

    const float* axisData = &this->unk10;
    axial.x = axialDistance * axisData[0];
    axial.y = axialDistance * axisData[1];
    axial.z = axialDistance * axisData[2];
    *(__m128*)outPosition = _mm_add_ps(*(__m128*)&axial, *(__m128*)&radial);

    if (normalsAsDirection) {
        if (invertNormals) {
            AlignedVector3 neg;
            neg.x = -outNormal->x;
            neg.y = -outNormal->y;
            neg.z = -outNormal->z;
            *(__m128*)outNormal = *(__m128*)&neg;
        }
    } else {
        *(__m128*)outNormal = *(__m128*)Vector3::UnitZ();
    }
}

// From src/Rendering/0x0053F380_GraphicsStructures_SpriteParticle_GetPercentLifeElapsed.cpp
// FUNCTION: 0x0053F380
float GraphicsStructures::SpriteParticle::GetPercentLifeElapsed()
{
    float r;
    if (inverseLife != -1.0f) {
        if (age < 0.0f) r = 1.0f;
        else {
            double p = (volatile float&)age * inverseLife;
            if (p >= 1.0f) r = 1.0f;
            else r = (float)p;
        }
    } else r = 0.0f;
    return r;
}
