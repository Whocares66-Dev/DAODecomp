#include "Renderer/CShadowCasterCuller.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/LightManagerDefault.h" // verified class header (tools/adopt.py)
struct PaddingByte
{
    unsigned char value;
};
#define char PaddingByte
#include "Math/Sphere.h"
#undef char
#include "Graphics/ISceneInstance.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IRenderable.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "Eclipse/IGraphicsInternal.h"

extern Eclipse::IGraphicsInternal *g_graphics;

__forceinline Math::Sphere::~Sphere()
{
}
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

__declspec(align(16)) struct Matrix
{
    float a[16];
};

struct Four
{
    float x, y, z, w;
};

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

// From
// src/Rendering/0x00A24160_Renderer_CShadowCasterCuller_CShadowCasterCuller.cpp
// FUNCTION: 0x00A24160
Renderer::CShadowCasterCuller::CShadowCasterCuller()
    : IGenericMeshFrustumCuller(1), sunDirection(0.0f, 0.0f, 0.0f), anchorPosition(0.0f, 0.0f, 0.0f)
{
    terrainCategoryMask = Graphics::ParseMaterialCategories(L"terrain");
}

// From src/Rendering/0x00A246D0_Renderer_CShadowCasterCuller_SetCamera.cpp
// FUNCTION: 0x00A246D0
void Renderer::CShadowCasterCuller::SetCamera(ICameraInternal *camera)
{
    IGenericMeshFrustumCuller::SetCamera(camera);
    __declspec(align(16)) Four local;
    local.x = 0.0f;
    local.y = 0.0f;
    local.z = 0.0f;
    local.w = 1.0f;
    __declspec(align(16)) Four out;
    LightManagerDefault *mgr = (LightManagerDefault *)g_graphics->GetCurrentScene()->GetManager(1);
    if (mgr != 0)
    {
        mgr->GetShadowDirection((float *)&local);
    }
    float *pfVar1 = Math::Vector4f::NormalizedXYZ((float *)&out, (float *)&local);
    if ((float *)&local != pfVar1)
    {
        local = *(Four *)pfVar1;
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
// src/Rendering/0x00A247F0_Renderer_CShadowCasterCuller_SweepSphereAgainstPlane.cpp
// FUNCTION: 0x00A247F0
bool Renderer::CShadowCasterCuller::SweepSphereAgainstPlane(float *outLo, float *outHi, int plane, float *point,
                                                            float radius)
{
    static float s_infiniteTime = 1e32f;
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
                Four v, out;
                Matrix rows;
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

inline Math::CollisionObject::~CollisionObject()
{
}

float Renderer::CShadowCasterCuller::s_defaultCasterDistance = 50.0f;
float Renderer::CShadowCasterCuller::s_farPlaneScale = 20.0f;
