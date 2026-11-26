#include "Renderer/ShadowMaps/Partition.h"
#include <vector>
#include <xmmintrin.h>
#include <new>
#include "Math/AABB.h"
#include <math.h>
#include "Math/AABB.h"  // verified class header (tools/adopt.py)
#include "Math/CollisionObject.h"  // verified class header (tools/adopt.py)
#include "Math/Plane.h"  // verified class header (tools/adopt.py)
#include "Math/Matrix4x4f.h"
#include "Umbra/Camera.h"
#include "Umbra/ReferenceCount.h"

__forceinline static void CopyMatrixRows(float* __restrict dst, float* __restrict src)
{
    *(__m128*)&dst[0] = *(__m128*)&src[0];
    *(__m128*)&dst[4] = *(__m128*)&src[4];
    *(__m128*)&dst[8] = *(__m128*)&src[8];
    *(__m128*)&dst[12] = *(__m128*)&src[12];
}

namespace Renderer {
namespace ShadowMaps {
extern Math::Matrix4x4f s_lightViewMatrix;
}
}

static __forceinline void CopyBounds(Math::AABB& dest, Math::AABB* world) {
    dest.CollisionObject::operator=(world);
    *(__m128*)&dest.min = *(const __m128*)&world->min;
    *(__m128*)&dest.max = *(const __m128*)&world->max;
    *(__m128*)&dest.center = *(const __m128*)&world->center;
}

namespace Renderer {
namespace ShadowMaps {
class SliceBounds {
public:
    int pad0[0x118 / 4];
    float a118;
    int pad1[(0x128 - 0x11C) / 4];
    float a128;
};
}
}

inline Math::CollisionObject::~CollisionObject() {}

inline Math::Plane::~Plane() {}

struct PartitionBoundsStorage {
    unsigned char data[0x140];
    ~PartitionBoundsStorage() {
        ((Math::CollisionObject*)data)->Math::CollisionObject::~CollisionObject();
    }
};


// From src/Rendering/0x00451790_Renderer_ShadowMaps_Partition_SetUmbraCameraParameters.cpp
// FUNCTION: 0x00451790
void Renderer::ShadowMaps::Partition::SetUmbraCameraParameters(void* settings, void* desc)
{
    int size = *(int*)((char*)desc + 4);
    ((Umbra::Camera*)umbraCamera)->setParameters(size, size, 1, 1.0f, 1.0f);
}

// From src/Rendering/0x004517D0_Renderer_ShadowMaps_Partition_HasCasters.cpp
// FUNCTION: 0x004517D0
bool Renderer::ShadowMaps::Partition::HasCasters() const
{
    return casterCount > 0 ? true : false;
}

// From src/Rendering/0x004517F0_Renderer_ShadowMaps_Partition_Invalidate.cpp
// FUNCTION: 0x004517F0
void Renderer::ShadowMaps::Partition::Invalidate()
{
    previousBoundsValid = false;
}

// From src/Rendering/0x00451D00_Renderer_ShadowMaps_Partition_Reset.cpp
// FUNCTION: 0x00451D00
void Renderer::ShadowMaps::Partition::Reset()
{
    sliceStart = 0.0f;
    sliceEnd = 1.0f;
    CopyMatrixRows(projection.m, (float*)Math::Matrix4x4f::GetIdentity());
    CopyMatrixRows(projectionView.m, (float*)Math::Matrix4x4f::GetIdentity());
    CopyMatrixRows(textureMatrix.m, (float*)Math::Matrix4x4f::GetIdentity());
    shadowTarget = 0;
    clearFilter = 0;
    previousBoundsValid = false;
    casterCount = 0;
}

// From src/Rendering/0x004534A0_Renderer_ShadowMaps_Partition_ComputeLightSpaceBounds.cpp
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

// From src/Rendering/0x00453680_Renderer_ShadowMaps_Partition_BuildLightSpaceHull.cpp
// FUNCTION: 0x00453680
void Renderer::ShadowMaps::Partition::BuildLightSpaceHull()
{
    ComputeLightSpaceBounds();
    Math::AABB* cb = &casterBounds;
    SliceBounds* sb = (SliceBounds*)((char*)cb - (0x3F0 - 0x170));
    float t = (sb->a118 - sb->a128) * ((Partition*)((char*)cb - 0x3F0))->depthReachFactor;
    t = fabsf(t);
    ((Partition*)((char*)cb - 0x3F0))->depthReach = t;
    cb->min.x = 9.999999944957273e+32f;
    cb->min.y = 9.999999944957273e+32f;
    cb->min.z = -9.999999944957273e+32f;
    cb->UpdateCenter();
    cb->max.x = -9.999999944957273e+32f;
    cb->max.y = -9.999999944957273e+32f;
    cb->max.z = 9.999999944957273e+32f;
    cb->UpdateCenter();
}

// From src/Rendering/0x00453870_Renderer_ShadowMaps_Partition_Partition.cpp
// FUNCTION: 0x00453870
Renderer::ShadowMaps::Partition::~Partition()
{
    Reset();
    ((Umbra::ReferenceCount*)umbraCamera)->release();
    umbraCamera = 0;
}
