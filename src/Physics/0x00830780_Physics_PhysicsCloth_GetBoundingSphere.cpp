#include "Math/Sphere.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <math.h>
#include <xmmintrin.h>
struct Vec3 { float x,y,z; };
namespace Math {  }
namespace Physics {
NxVec3 ToNxVec3(const Vec3&);
class PhysicsCloth { public: int pad0[6]; NxCloth* nxCloth; void GetBoundingSphere(Math::Sphere*); };
}
// FUNCTION: 0x00830780
void Physics::PhysicsCloth::GetBoundingSphere(Math::Sphere* outSphere) {
    NxBounds3 b;
    nxCloth->getWorldBounds(b);
    __declspec(align(16)) NxVec3 half; NxVec3 center;
    b.getExtents(half);
    b.getCenter(center);
    float r = half.magnitude();
    outSphere->Set((const __m128*)&ToNxVec3(*(Vec3*)&center), &r);
}


