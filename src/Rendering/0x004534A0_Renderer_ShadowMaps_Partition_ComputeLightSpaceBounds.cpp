#include <new>
#include "Math/AABB.h"
namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    __m128 r0, r1, r2, r3;
    static float* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
};
}
namespace Renderer { namespace ShadowMaps {
extern Math::Matrix4x4f s_lightViewMatrix;
class Partition { public: void ComputeLightSpaceBounds(); int pad0[0xD0/4]; Math::Vector4f sliceCorners[8]; int pad1[8]; Math::AABB sliceBounds, sliceWorldBounds; };
}}
static __forceinline void CopyBounds(Math::AABB& dest, Math::AABB* world) {
    dest.CollisionObject::operator=(world);
    *(__m128*)&dest.min = *(const __m128*)&world->min;
    *(__m128*)&dest.max = *(const __m128*)&world->max;
    *(__m128*)&dest.center = *(const __m128*)&world->center;
}

// FUNCTION: 0x004534A0
void Renderer::ShadowMaps::Partition::ComputeLightSpaceBounds() {
    float minX=1e33f, maxX=-1e33f, maxZ=-1e33f, maxY=-1e33f, minZ=1e33f, minY=1e33f;
    float* p=&sliceCorners[0].z;
    for(int i=8;i!=0;--i) {
        Math::Vector4f in;
        in.x=p[-2]; in.y=p[-1]; in.z=p[0]; in.w=1.0f;
        Math::Vector4f out;
        float* r=Math::Matrix4x4f::MultiplyVector4((float*)&out,(float*)&s_lightViewMatrix,&in.x);
        Math::Vector4f v;
        v.x=r[0]; v.y=r[1]; v.z=r[2]; v.w=r[3];
        v.NormalizeW();
        Math::Vector4f c;
        *(__m128*)&c = *(const __m128*)&v;
        if(!(minX<c.x)) minX=c.x;
        if(!(c.x<maxX)) maxX=c.x;
        if (maxY > c.y) {} else maxY=c.y;
        if(!(minY<c.y)) minY=c.y;
        if (maxZ > c.z) {} else maxZ=c.z;
        if(!(minZ<c.z)) minZ=c.z;
        p+=4;
    }
    Math::AABB& bounds=sliceBounds;
    bounds.min.x=minX; bounds.min.y=minY; bounds.min.z=maxZ; bounds.UpdateCenter();
    bounds.max.x=maxX; bounds.max.y=maxY; bounds.max.z=minZ; bounds.UpdateCenter();
    __declspec(align(16)) void* storage[sizeof(Math::AABB) / sizeof(void*)];
    Math::AABB* world = new (storage) Math::AABB(sliceCorners,8);
    CopyBounds(sliceWorldBounds, world);
}



