#include <xmmintrin.h>
namespace Math {
struct __declspec(align(16)) Vector4f {
    float x,y,z,w;
    Vector4f() {}
    __forceinline Vector4f(const Vector4f& v) { *(__m128*)this = *(const __m128*)&v; }
    Vector4f* NormalizeW();
};
struct Matrix4x4f { float m[16]; static float* __cdecl MultiplyVector4(float*,float*,float*); };
class CollisionObject { public: void* operator=(void*); int pad0[0x110/4]; };
class AABB : public CollisionObject {
public:
    AABB(void*,unsigned int) throw();
    void UpdateCenter();
    Vector4f min, max, center;
    __forceinline AABB& operator=(const AABB& a) {
        CollisionObject::operator=((void*)&a);
        *(__m128*)&min = *(const __m128*)&a.min;
        *(__m128*)&max = *(const __m128*)&a.max;
        *(__m128*)&center = *(const __m128*)&a.center;
        return *this;
    }
};
}
namespace Renderer { namespace ShadowMaps {
extern Math::Matrix4x4f s_lightViewMatrix;
class Partition { public: void ComputeLightSpaceBounds(); int pad0[0xD0/4]; Math::Vector4f sliceCorners[8]; int pad1[8]; Math::AABB sliceBounds, sliceWorldBounds; };
}}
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
        Math::Vector4f c=v;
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
    sliceWorldBounds=Math::AABB(sliceCorners,8);
}



