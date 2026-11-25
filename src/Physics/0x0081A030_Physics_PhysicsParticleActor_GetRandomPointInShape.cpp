#include "Math/Vector3f.h"
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <xmmintrin.h>
class GeodesicSphere { public: Vector3f* GetRandomVertex(); };
float RandomUnitFloat();


namespace Physics {
Vector3f ToNxVec3(const NxVec3& v);
GeodesicSphere* GetGeodesicSphere();
class PhysicsParticleActor { public: Vector3f* GetRandomPointInShape(Vector3f* out, NxShape* shape); };
}
// FUNCTION: 0x0081A030
Vector3f* Physics::PhysicsParticleActor::GetRandomPointInShape(Vector3f* out, NxShape* shape)
{
    if (!shape) { const Vector3& z = Vector3::Zero(); out->x=z.x; out->y=z.y; out->z=z.z; return out; }
    if (shape->isBox()) {
        NxBoxShape* box = shape->isBox();
        Vector3f a = ToNxVec3(box->getGlobalPosition());
        Vector3f b = ToNxVec3(box->getDimensions());
        static unsigned int s_randomSeed;
        unsigned int c1 = s_randomSeed * 0x343fd + 0x269ec3;
        unsigned int c2 = c1 * 0x343fd + 0x269ec3;
        unsigned int c3 = c2 * 0x343fd + 0x269ec3;
        s_randomSeed = c3;
        int r3 = (c3 >> 16) & 0x7fff;
        int r2 = (c2 >> 16) & 0x7fff;
        int r1 = (c1 >> 16) & 0x7fff;
        out->x = (float)(r3 * 6.103701889514923e-05 - 1.0) * b.x + a.x;
        out->y = (float)(r2 * 6.103701889514923e-05 - 1.0) * b.y + a.y;
        out->z = (float)((float)r1 * 6.103701889514923e-05 - 1.0) * b.z + a.z;
        return out;
    }
    if (shape->isSphere()) {
        __declspec(align(16)) float tmp[4];
        NxSphere sphere;
        shape->isSphere()->getWorldSphere(sphere);
        Vector3f center = ToNxVec3(sphere.center);
        float radius = sphere.radius;
        float rnd = RandomUnitFloat();
        Vector3f* v = GetGeodesicSphere()->GetRandomVertex();
        float k = rnd * radius;
        tmp[0] = v->x*k; tmp[1] = v->y*k; tmp[2] = v->z*k;
        *(__m128*)out = _mm_add_ps(*(__m128*)&center, *(__m128*)tmp);
        return out;
    }
    const Vector3& z = Vector3::Zero(); out->x=z.x; out->y=z.y; out->z=z.z;
    return out;
}




