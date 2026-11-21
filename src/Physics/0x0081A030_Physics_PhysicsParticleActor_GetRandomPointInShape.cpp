#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <xmmintrin.h>
struct __declspec(align(16)) Vec3 { float x,y,z; Vec3():x(0),y(0),z(0) {} };
class Vector3 { public: static Vec3* Zero(); };
inline Vec3* Vector3::Zero() { static Vec3 s_vector; return &s_vector; }
class GeodesicSphere { public: Vec3* GetRandomVertex(); };
float RandomUnitFloat();


namespace Physics {
Vec3 ToNxVec3(const NxVec3& v);
GeodesicSphere* GetGeodesicSphere();
class PhysicsParticleActor { public: Vec3* GetRandomPointInShape(Vec3* out, NxShape* shape); };
}
// FUNCTION: 0x0081A030
Vec3* Physics::PhysicsParticleActor::GetRandomPointInShape(Vec3* out, NxShape* shape)
{
    if (!shape) { Vec3* z = Vector3::Zero(); out->x=z->x; out->y=z->y; out->z=z->z; return out; }
    if (shape->isBox()) {
        NxBoxShape* box = shape->isBox();
        Vec3 a = ToNxVec3(box->getGlobalPosition());
        Vec3 b = ToNxVec3(box->getDimensions());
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
        Vec3 center = ToNxVec3(sphere.center);
        float radius = sphere.radius;
        float rnd = RandomUnitFloat();
        Vec3* v = GetGeodesicSphere()->GetRandomVertex();
        float k = rnd * radius;
        tmp[0] = v->x*k; tmp[1] = v->y*k; tmp[2] = v->z*k;
        *(__m128*)out = _mm_add_ps(*(__m128*)&center, *(__m128*)tmp);
        return out;
    }
    Vec3* z = Vector3::Zero(); out->x=z->x; out->y=z->y; out->z=z->z;
    return out;
}




