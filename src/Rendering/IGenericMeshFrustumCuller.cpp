// The original translation unit of the object 0x00A23F50..0x00A25240 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/CShadowCasterCuller.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/LightManagerDefault.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IRenderable.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Math/Sphere.h"
#include "Graphics/ISceneInstance.h"

extern Eclipse::IGraphicsInternal *g_graphics;

namespace Graphics
{
unsigned long long ParseMaterialCategories(const wchar_t *name);

}

__forceinline float Dot(const float *a, const float *b)
{
    return a[1] * b[1] + a[0] * b[0] + a[2] * b[2];
}

__declspec(align(16)) struct Vec3
{
    float x, y, z, w;
    Vec3() : x(0), y(0), z(0)
    {
    }
};

__declspec(align(16)) struct ShadowCullMatrix
{
    float a[16];
};

#include "Renderer/IGenericMeshFrustumCuller.h"
#include "Math/AABB.h"
#include "VC8VectorAccess.h"
#include "GraphicsStructures/ObjectNodeCloth.h"

void __cdecl _invalid_parameter_noinfo();

__forceinline float Dot(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.z * b.z + (a.x * b.x + a.y * b.y);
}

__declspec(align(16)) struct Matrix
{
    float a0, a1, a2, a3, b0, b1, b2, b3, c0, c1, c2, c3, d0, d1, d2, d3;
};

#include "Renderer/ICuller.h"

// ~ICuller 0x00A23F90 is inline: its out-of-line copy is emitted by
// IGenericMeshFrustumCuller.cpp.

// From
// src/Rendering/0x00A23F50_Renderer_CShadowCasterCuller_IsCasterCandidate.cpp
// FUNCTION: 0x00A23F50
bool Renderer::CShadowCasterCuller::IsCasterCandidate(GraphicsStructures::ObjectNodeMesh *node)
{
    if (node->slot08())
    {
        if (!node->GetByte1C9())
        {
            return true;
        }
    }
    return false;
}

// The inline destructor of the culling interface: its out-of-line copy is
// emitted with the ICuller vftable that the IGenericMeshFrustumCuller
// constructor builds.
// FUNCTION: 0x00A23F90 Renderer::ICuller::~ICuller

// From
// src/Rendering/0x00A23FD0_Renderer_IGenericMeshFrustumCuller_IGenericMeshFrustumCuller.cpp
// FUNCTION: 0x00A23FD0
Renderer::IGenericMeshFrustumCuller::IGenericMeshFrustumCuller(int kind) : ICuller(kind)
{
    cameraPosition.x = 0.0;
    cameraPosition.y = 0.0;
    cameraPosition.z = 0.0;
    cameraForward.x = 0.0;
    cameraForward.y = 0.0;
    cameraForward.z = 0.0;
    cameraRight.x = 0.0;
    cameraRight.y = 0.0;
    cameraRight.z = 0.0;
    cameraUp.x = 0.0;
    cameraUp.y = 0.0;
    cameraUp.z = 0.0;
}

// From
// src/Rendering/0x00A240D0_Renderer_IGenericMeshFrustumCuller_IGenericMeshFrustumCuller.cpp
// FUNCTION: 0x00A240D0
Renderer::IGenericMeshFrustumCuller::~IGenericMeshFrustumCuller()
{
}

// From
// src/Rendering/0x00A24160_Renderer_CShadowCasterCuller_CShadowCasterCuller.cpp
// FUNCTION: 0x00A24160
Renderer::CShadowCasterCuller::CShadowCasterCuller()
    : IGenericMeshFrustumCuller(1), sunDirection(0.0f, 0.0f, 0.0f), anchorPosition(0.0f, 0.0f, 0.0f)
{
    terrainCategoryMask = Graphics::ParseMaterialCategories(L"terrain");
}

// From src/Rendering/0x00A24220_Renderer_ICuller_Create.cpp
// FUNCTION: 0x00A24220
Renderer::ICuller *__cdecl Renderer::ICuller::Create(int kind)
{
    if (kind == 0)
    {
        return new ::Renderer::IGenericMeshFrustumCuller(0);
    }
    else if (kind == 1)
    {
        return new ::Renderer::CShadowCasterCuller();
    }
    return 0;
}

// From
// src/Rendering/0x00A242D0_Renderer_IGenericMeshFrustumCuller_SetCamera.cpp
// FUNCTION: 0x00A242D0
void Renderer::IGenericMeshFrustumCuller::SetCamera(ICameraInternal *camera)
{
    isPerspective = camera->IsPerspective();
    if (isPerspective)
    {
        camera->GetPosition((float *)&cameraPosition);
        Math::Vector4f *fwd = &cameraForward;
        camera->GetForward((float *)fwd);
        camera->GetRight((float *)&cameraRight);
        struct
        {
            float unused, halfFov, aspect;
            volatile float temp;
            __m128 up;
        } v;
        v.up.m128_f32[0] = cameraRight.y * fwd->z - cameraRight.z * fwd->y;
        double fx = ((volatile Math::Vector4f *)fwd)->x;
        v.up.m128_f32[1] = fx * cameraRight.z - cameraRight.x * fwd->z;
        v.up.m128_f32[2] = cameraRight.x * fwd->y - fwd->x * cameraRight.y;
        cameraUp.v = v.up;
        v.halfFov = (float)(camera->GetFieldOfView() * 0.5);
        v.aspect = camera->GetAspectRatio();
        v.temp = cos((double)v.halfFov);
        secSideHigh = 1.0 / v.temp;
        v.temp = v.aspect * v.halfFov;
        v.temp = cos((double)v.temp);
        secSideWide = 1.0 / v.temp;
        v.temp = tan((double)v.halfFov);
        v.temp = v.temp;
        double tanH = v.temp;
        tanSideHigh = tanH;
        tanSideWide = tanH * v.aspect;
        nearDistance = camera->GetNear();
        farDistance = camera->GetFar();
    }
    camera->GetFrustumPlanes(frustumPlanes);
    Math::AABB *vol = &volume;
    vol->min.x = 9.999999944957273e+32f;
    vol->min.y = 9.999999944957273e+32f;
    vol->min.z = 9.999999944957273e+32f;
    vol->UpdateCenter();
    vol->max.x = -9.999999944957273e+32f;
    vol->max.y = -9.999999944957273e+32f;
    vol->max.z = -9.999999944957273e+32f;
    vol->UpdateCenter();
}

// From
// src/Rendering/0x00A24490_Renderer_IGenericMeshFrustumCuller_TestObject.cpp
// FUNCTION: 0x00A24490
bool Renderer::IGenericMeshFrustumCuller::TestObject(Graphics::IRenderable *object)
{
    if (object != 0)
    {
        Math::Vector4f center;
        float radius;
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
        if (object->GetWorldBoundingSphere(&center, &radius))
        {
            if (!TestSphere((float *)&center, radius))
                return false;
        }
        return true;
    }
    return false;
}

// From
// src/Rendering/0x00A24500_Renderer_IGenericMeshFrustumCuller_TestSphere.cpp
// FUNCTION: 0x00A24500
bool Renderer::IGenericMeshFrustumCuller::TestSphere(float *center, float radius)
{
    if (isPerspective)
    {
        __declspec(align(16)) struct Quad
        {
            float x, y, z, w;
        } dq;
        *(__m128 *)&dq = _mm_sub_ps(*(__m128 *)center, *(__m128 *)&cameraPosition.x);
        float fwd = cameraForward.z * dq.z + (cameraForward.x * dq.x + cameraForward.y * dq.y);
        if (fwd > radius + farDistance || fwd < nearDistance - radius)
            return false;
        float r = cameraRight.y * dq.y + cameraRight.x * dq.x + cameraRight.z * dq.z;
        r = fabsf(r);
        if (r > (float)(tanSideWide * fwd) + (float)(secSideWide * radius))
            return false;
        float u = fabsf(cameraUp.y * dq.y + cameraUp.x * dq.x + cameraUp.z * dq.z);
        if (u > (float)(tanSideHigh * fwd) + (float)(secSideHigh * radius))
            return false;
    }
    else
    {
        unsigned int i = 0;
        float *p = (float *)&frustumPlanes[0] + 6;
        do
        {
            float v = Dot(*(Math::Vector4f *)(p - 2), *(Math::Vector4f *)center) + p[1];
            if (v <= -radius)
                return false;
            i = i + 1;
            p = p + 8;
        } while (i < 6);
    }
    return true;
}

// From src/Rendering/0x00A246D0_Renderer_CShadowCasterCuller_SetCamera.cpp
// FUNCTION: 0x00A246D0
void Renderer::CShadowCasterCuller::SetCamera(ICameraInternal *camera)
{
    IGenericMeshFrustumCuller::SetCamera(camera);
    __declspec(align(16)) Math::Vector4f local;
    local.x = 0.0f;
    local.y = 0.0f;
    local.z = 0.0f;
    local.w = 1.0f;
    __declspec(align(16)) Math::Vector4f out;
    LightManagerDefault *mgr = (LightManagerDefault *)g_graphics->GetCurrentScene()->GetManager(1);
    if (mgr != 0)
    {
        mgr->GetShadowDirection((float *)&local);
    }
    float *pfVar1 = Math::Vector4f::NormalizedXYZ((float *)&out, (float *)&local);
    if ((float *)&local != pfVar1)
    {
        local = *(Math::Vector4f *)pfVar1;
    }
    sunDirection.x = local.x;
    sunDirection.y = local.y;
    sunDirection.z = local.z;
    float t = camera->GetFar() * s_farPlaneScale;
    rangeSquared = t * t;
    sweepLimit = s_defaultCasterDistance;
    camera->GetPosition((float *)&anchorPosition);
}

// From
// src/Rendering/0x00A247B0_Renderer_IGenericMeshFrustumCuller_MatchesCategory.cpp
// FUNCTION: 0x00A247B0
bool Renderer::IGenericMeshFrustumCuller::MatchesCategory(Graphics::IBaseObject *object)
{
    unsigned int flags = flagsMask;
    unsigned int objFlags = object->GetFlags();
    if ((flags & 1) && (objFlags & 0x400))
        return true;
    if ((flags & 2) && (objFlags & 0x800))
        return true;
    return false;
}

static const float s_infiniteTime = 1e32f;

// From
// src/Rendering/0x00A247F0_Renderer_CShadowCasterCuller_SweepSphereAgainstPlane.cpp
// FUNCTION: 0x00A247F0
bool Renderer::CShadowCasterCuller::SweepSphereAgainstPlane(float *outLo, float *outHi, int plane, float *point,
                                                            float radius)
{
    float dot = Dot((float *)&frustumPlanes[plane].normal, &sunDirection.x);
    float d0 = Dot((float *)&frustumPlanes[plane].normal, point);
    float dist = d0 + frustumPlanes[plane].normal.w;
    if (dot == 0.0f)
    {
        if (dist >= -radius)
        {
            *outLo = 0.0f;
            *outHi = s_infiniteTime;
            return true;
        }
        return false;
    }
    float t1 = (radius - dist) / dot;
    float t2 = (-radius - dist) / dot;
    if (t1 < t2)
    {
        radius = t1;
    }
    else
    {
        radius = t2;
    }
    *outLo = radius;
    if (t1 > t2)
    {
        radius = t1;
    }
    else
    {
        radius = t2;
    }
    *outHi = radius;
    return true;
}

// From src/Rendering/0x00A24930_Renderer_IGenericMeshFrustumCuller_TestNode.cpp
// FUNCTION: 0x00A24930
bool Renderer::IGenericMeshFrustumCuller::TestNode(Graphics::IRenderableNode *const renderableInterface)
{
    Math::Vector4f c(0.0f, 0.0f, 0.0f);
    Math::Vector4f v, out;
    Matrix rows;
    Math::AABB box;
    Math::Sphere sphere;
    int kind = renderableInterface->GetKind();
    if (kind == 1)
    {
        GraphicsStructures::ObjectNodeMesh *node =
            static_cast<GraphicsStructures::ObjectNodeMesh *>(renderableInterface);
        if (node->GetMeshChunkFlag_0x1D0() != 0)
        {
            node->GetBounds(&sphere, &box);
            float *m = node->GetWorldMatrix();
            *(__m128 *)&rows.a0 = *(__m128 *)(m + 0);
            v.x = sphere.center.x;
            *(__m128 *)&rows.b0 = *(__m128 *)(m + 4);
            v.y = sphere.center.y;
            *(__m128 *)&rows.c0 = *(__m128 *)(m + 8);
            v.z = sphere.center.z;
            v.w = 1.0f;
            *(__m128 *)&rows.d0 = *(__m128 *)(m + 12);
            c.NormalizedW(Math::Matrix4x4f::MultiplyVector4((float *)&out, (float *)&rows, (float *)&v));
            return TestSphere((float *)&c, sphere.radius) != 0;
        }
        return true;
    }
    if (kind == 6 || kind == 7 || kind == 0x13 || kind == 0x14)
        return true;
    if (kind == 0xb)
    {
        GraphicsStructures::SpeedTreeForest *forest =
            static_cast<GraphicsStructures::SpeedTreeForest *>(renderableInterface);
        if (forest->GetModelGroupCount() != 0)
        {
            float radius = forest->bounds.radius;
            return TestSphere(&forest->bounds.center.x, radius);
        }
        return false;
    }
    if (kind == 10)
    {
        GraphicsStructures::ObjectNodeCloth *cloth =
            static_cast<GraphicsStructures::ObjectNodeCloth *>(renderableInterface);
        const Math::Sphere *bounds =
            static_cast<const GraphicsStructures::ObjectNodeCloth *>(cloth)->GetBoundingSphere();
        float radius = bounds->radius;
        if (!TestSphere((float *)&bounds->center, radius))
        {
            cloth->simulateGate = 0;
            return false;
        }
        cloth->simulateGate = 1;
        return true;
    }
    return true;
}

// From
// src/Rendering/0x00A24BB0_Renderer_CShadowCasterCuller_IsSphereReachable.cpp
// FUNCTION: 0x00A24BB0
bool Renderer::CShadowCasterCuller::IsSphereReachable(float *center, float radius)
{
    __declspec(align(16)) struct
    {
        float x, y, z, w;
    } d;
    __m128 a = _mm_load_ps(&anchorPosition.x);
    __m128 c = _mm_load_ps(center);
    __m128 r = _mm_sub_ps(c, a);
    _mm_store_ps(&d.x, r);
    float dist = (d.y * d.y + d.x * d.x) + d.z * d.z;
    if (!(dist > rangeSquared))
    {
        if (!IGenericMeshFrustumCuller::TestSphere(center, radius))
        {
            int plane = 0;
            struct
            {
                float x, y, z;
            } p;
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = 0.0f;
            do
            {
                float t18;
                float t14;
                if (SweepSphereAgainstPlane(&t18, &t14, plane, center, radius))
                {
                    float t = -1.0f;
                    if (t18 >= 0.0f && t18 < sweepLimit)
                    {
                        t = t18;
                    }
                    if (t14 >= 0.0f && t14 < sweepLimit)
                    {
                        t = t14;
                    }
                    if (t >= 0.0f)
                    {
                        p.x = sunDirection.x * t + center[0];
                        p.y = sunDirection.y * t + center[1];
                        p.z = t * sunDirection.z + center[2];
                        float r2 = radius * 1.100000023841858;
                        if (IGenericMeshFrustumCuller::TestSphere((float *)&p, r2))
                        {
                            return true;
                        }
                    }
                }
                plane = plane + 1;
            } while (plane < 6);
        }
        else
        {
            return true;
        }
    }
    return false;
}

// From src/Rendering/0x00A24D30_Renderer_CShadowCasterCuller_TestSphere.cpp
// FUNCTION: 0x00A24D30
bool Renderer::CShadowCasterCuller::TestSphere(float *center, float radius)
{
    bool reachable = IsSphereReachable(center, radius);
    if (reachable)
    {
        __declspec(align(16)) struct Box
        {
            struct V
            {
                float x, y, z;
            } hi;
            int pad;
            V lo;
        } box;
        box.lo.x = center[0] - radius;
        box.lo.y = center[1] - radius;
        box.lo.z = center[2] - radius;
        box.hi.x = center[0] + radius;
        box.hi.y = center[1] + radius;
        box.hi.z = center[2] + radius;
        Math::AABB *volume = (Math::AABB *)&this->volume;
        volume->Merge((float *)&box.lo, (float *)&box.hi);
        return true;
    }
    return false;
}

// From src/Rendering/0x00A24DB0_Renderer_CShadowCasterCuller_TestObject.cpp
// FUNCTION: 0x00A24DB0
bool Renderer::CShadowCasterCuller::TestObject(Graphics::IRenderable *object)
{
    if (object != 0)
    {
        Vec3 center;
        float radius;
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
        if (object->GetWorldBoundingSphere((Math::Vector4f *)&center, &radius))
        {
            if (!IsSphereReachable((float *)&center, radius))
            {
                return false;
            }
            if (!MatchesCategory(static_cast<GraphicsStructures::Object *>(object)))
            {
                Vec3 b;
                Vec3 a;
                b.x = 0.0f;
                b.y = 0.0f;
                b.z = 0.0f;
                a.x = 0.0f;
                a.y = 0.0f;
                a.z = 0.0f;
                static_cast<GraphicsStructures::Object *>(object->GetAnimatable())->GetBounds(&b.x, &a.x, true);
                Math::AABB *volume = (Math::AABB *)&this->volume;
                volume->Merge((float *)&b.x, (float *)&a.x);
            }
        }
        return true;
    }
    return false;
}

// From src/Rendering/0x00A24E80_Renderer_CShadowCasterCuller_TestNode.cpp
// FUNCTION: 0x00A24E80
bool Renderer::CShadowCasterCuller::TestNode(Graphics::IRenderableNode *node)
{
    int kind = node->GetKind();
    Math::Vector4f center;
    center.x = 0;
    center.y = 0;
    center.z = 0;
    bool result;
    bool merge = false;
    Vec3 minv, maxv;
    float radius;
    if (kind == 1)
    {
        GraphicsStructures::ObjectNodeMesh *object = static_cast<GraphicsStructures::ObjectNodeMesh *>(node);
        if (IsCasterCandidate(object))
        {
            if (!object->GetMeshChunkFlag_0x1D0())
            {
                result = true;
                goto done;
            }
            {
                Math::AABB box;
                Math::Sphere sphere;
                result = true;
                object->GetBounds(&sphere, &box);
                float *m = object->GetWorldMatrix();
                Math::Vector4f v, out;
                ShadowCullMatrix rows;
                *(__m128 *)&rows.a[0] = *(__m128 *)(m + 0);
                v.x = sphere.center.x;
                *(__m128 *)&rows.a[4] = *(__m128 *)(m + 4);
                v.y = sphere.center.y;
                *(__m128 *)&rows.a[8] = *(__m128 *)(m + 8);
                v.z = sphere.center.z;
                v.w = 1.0f;
                *(__m128 *)&rows.a[12] = *(__m128 *)(m + 12);
                center.NormalizedW(Math::Matrix4x4f::MultiplyVector4((float *)&out, rows.a, (float *)&v));
                radius = sphere.radius;
                if (!MatchesCategory(object->owner))
                {
                    merge = true;
                    minv.x = center.x - radius;
                    minv.y = center.y - radius;
                    minv.z = center.z - radius;
                    maxv.x = center.x + radius;
                    maxv.y = center.y + radius;
                    maxv.z = center.z + radius;
                }
            }
        }
        else
            return false;
    }
    else if (kind == 11)
    {
        GraphicsStructures::SpeedTreeForest *forest = static_cast<GraphicsStructures::SpeedTreeForest *>(node);
        if (!forest->GetModelGroupCount())
            goto failed;
        radius = forest->bounds.radius;
        *(__m128 *)&center = *(const __m128 *)&forest->bounds.center;
        merge = true;
        minv.x = center.x - radius;
        minv.y = center.y - radius;
        minv.z = center.z - radius;
        maxv.x = center.x + radius;
        maxv.y = center.y + radius;
        maxv.z = center.z + radius;
    }
    else
    {
        result = true;
        goto done;
    }
    result = IsSphereReachable(&center.x, radius);
    if (merge && result)
        volume.Merge(&minv.x, &maxv.x);
done:
    return result;
failed:
    return false;
}

float Renderer::CShadowCasterCuller::s_defaultCasterDistance = 50.0f;

float Renderer::CShadowCasterCuller::s_farPlaneScale = 20.0f;

// From
// src/Rendering/0x00A25150_Renderer_IGenericMeshFrustumCuller_FilterNodes.cpp
// FUNCTION: 0x00A25150
void Renderer::IGenericMeshFrustumCuller::FilterNodes(std::vector<unsigned int> *inputList,
                                                      std::vector<unsigned int> *outputList)
{
    unsigned int *first = VC8VectorFirst(*inputList);
    if (first != 0)
    {
        int n = VC8VectorLast(*inputList) - first;
        if ((unsigned)n > 0)
        {
            unsigned int *p;
            if (n != 0)
            {
                if (first > VC8VectorLast(*inputList))
                    _invalid_parameter_noinfo();
                if (first >= VC8VectorLast(*inputList))
                    _invalid_parameter_noinfo();
                p = first;
            }
            else
            {
                p = 0;
            }
            for (int i = 0; i < n; ++i, ++p)
            {
                if (TestNode((Graphics::IRenderableNode *)*p))
                    outputList->push_back(*p);
            }
        }
    }
}

// From
// src/Rendering/0x00A251C0_Renderer_IGenericMeshFrustumCuller_FilterObjects.cpp
// FUNCTION: 0x00A251C0
void Renderer::IGenericMeshFrustumCuller::FilterObjects(std::vector<unsigned int> *inputList,
                                                        std::vector<unsigned int> *outputList)
{
    std::vector<unsigned int> *in = inputList;
    unsigned int *p = VC8VectorFirst(*in);
    unsigned int count;
    if (p == 0)
        count = 0;
    else
        count = ((int)VC8VectorLast(*in) - (int)p) >> 2;
    if (p != 0)
    {
        if ((unsigned)(VC8VectorLast(*in) - p) > 0)
        {
            if (p > VC8VectorLast(*in))
                _invalid_parameter_noinfo();
            if (p >= VC8VectorLast(*in))
                _invalid_parameter_noinfo();
        }
        else
        {
            p = 0;
        }
    }
    else
    {
        p = 0;
    }
    for (; count > 0; --count)
    {
        if (TestObject((Graphics::IRenderable *)*p))
            outputList->push_back(*p);
        ++p;
    }
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Renderer::IGenericMeshFrustumCuller::vf04()
{
}
