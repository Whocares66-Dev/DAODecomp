#include "Quaternion.h"

__forceinline float Dot(const Math::Vector4f& a, const Math::Vector4f& b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

namespace GraphicsStructures {
class MeshParticle {
public:
    MeshParticle();
    void GetOrientation(float* outQuat, const float* dir);

    Math::Vector4f position;      // +0x00
    Math::Vector4f velocity;      // +0x10
    float age;                    // +0x20
    float inverseLife;            // +0x24
    float scale;                  // +0x28
    float rotationSpeed;          // +0x2C
    float flipbookPosition;       // +0x30
    int pad0[3];                  // +0x34
    Math::Vector4f spinAxis;      // +0x40
    float spinAngle;              // +0x50
    bool movementSpreadDisabled;  // +0x54
    int pad1[2];                  // +0x58
};
}

// FUNCTION: 0x005ACA20
void GraphicsStructures::MeshParticle::GetOrientation(float* outQuat, const float* dir)
{
    float len2 = Dot(velocity, velocity);
    Quaternion q;
    Quaternion local_10;
    typedef Quaternion* (__cdecl *FromToWithResult)(Quaternion*, const Vector3*, const Vector3*);
    Quaternion* pq;
    if (len2 > 0.0f) {
        pq = reinterpret_cast<FromToWithResult>(&Quaternion::FromTo)(&q, (const Vector3*)dir, (const Vector3*)&velocity.x);
    } else {
        pq = reinterpret_cast<FromToWithResult>(&Quaternion::FromTo)(&q, Vector3::UnitZ(), (const Vector3*)dir);
    }
    outQuat[0] = pq->x;
    outQuat[1] = pq->y;
    outQuat[2] = pq->z;
    outQuat[3] = pq->w;
    Quaternion* b = q.FromAxisAngle(&spinAxis.x, spinAngle);
    // MSVC x86 returns this class through a caller-provided result buffer.
    typedef Quaternion* (__cdecl *MultiplyWithResult)(Quaternion*, const Quaternion&, const Quaternion&);
    Quaternion* m = reinterpret_cast<MultiplyWithResult>(&Quaternion::Multiply)(&local_10, *(Quaternion*)outQuat, *b);
    outQuat[0] = m->x;
    outQuat[1] = m->y;
    outQuat[2] = m->z;
    outQuat[3] = m->w;
}
