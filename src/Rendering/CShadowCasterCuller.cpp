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

__forceinline Math::Sphere::~Sphere()
{
}
class IObjectStandIn
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void *vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual bool vf1C(float *, float *);
};
class IRenderable
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual float *GetMatrix();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int GetKind();
};
namespace Renderer
{
struct ShadowSubObject
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual char v8();
};
} // namespace Renderer

namespace Renderer
{
struct ShadowNode
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual char s35();
    int pad[(0x180 - 4) / 4];
    ShadowSubObject sub;
};
} // namespace Renderer

namespace Graphics
{
unsigned long long ParseMaterialCategories(const wchar_t *name);
}

namespace Graphics
{
class IGraphics
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual ISceneInstance *vf24();
};
} // namespace Graphics

extern Graphics::IGraphics *g_graphics;

__forceinline float Dot(const float *a, const float *b)
{
    return a[1] * b[1] + a[0] * b[0] + a[2] * b[2];
}

class ISubObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(float *a, float *b, int c);
};

struct ISubHolder
{
    void *pad0;
    ISubObject sub;
};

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

namespace GraphicsStructures
{
class SpeedTreeForest
{
  public:
    unsigned int GetModelGroupCount();
};
} // namespace GraphicsStructures

class IObjectNode
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual bool vf84();
    virtual void vf88(Math::Sphere *, Math::AABB *);
};

// From
// src/Rendering/0x00A23F50_Renderer_CShadowCasterCuller_IsCasterCandidate.cpp
// FUNCTION: 0x00A23F50
bool __stdcall Renderer::CShadowCasterCuller::IsCasterCandidate(void *node)
{
    Renderer::ShadowNode *n = (Renderer::ShadowNode *)node;
    if (n->sub.v8())
    {
        if (!n->s35())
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
    : Renderer::IGenericMeshFrustumCuller(1), sunDirection(0.0f, 0.0f, 0.0f), anchorPosition(0.0f, 0.0f, 0.0f)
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
    Renderer::LightManagerDefault *mgr = (Renderer::LightManagerDefault *)g_graphics->vf24()->GetManager(1);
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
bool Renderer::CShadowCasterCuller::TestObject(IObjectStandIn *object)
{
    if (object != 0)
    {
        Vec3 center;
        float radius;
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
        if (object->vf1C((float *)&center, &radius))
        {
            if (!IsSphereReachable((float *)&center, radius))
            {
                return false;
            }
            char *q = (char *)object - 4;
            IObjectStandIn *sub = (q != 0) ? (IObjectStandIn *)(q + 8) : 0;
            if (!MatchesCategory(sub))
            {
                Vec3 b;
                Vec3 a;
                b.x = 0.0f;
                b.y = 0.0f;
                b.z = 0.0f;
                a.x = 0.0f;
                a.y = 0.0f;
                a.z = 0.0f;
                ISubHolder *h = (ISubHolder *)object->vf08();
                h->sub.vf14((float *)&b.x, (float *)&a.x, 1);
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
bool Renderer::CShadowCasterCuller::TestNode(IRenderable *node)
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
        IObjectNode *object = (IObjectNode *)((char *)node - 0x180);
        if (IsCasterCandidate(object))
        {
            if (!object->vf84())
            {
                result = true;
                goto done;
            }
            {
                Math::AABB box;
                Math::Sphere sphere;
                result = true;
                object->vf88(&sphere, &box);
                float *m = ((IRenderable *)((char *)object + 0x180))->GetMatrix();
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
                char *p = *(char **)((char *)object + 0x154);
                if (!MatchesCategory((IObjectStandIn *)(p ? p + 8 : 0)))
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
        if (!((GraphicsStructures::SpeedTreeForest *)node)->GetModelGroupCount())
            goto failed;
        radius = *(float *)((char *)node + 0x130);
        *(__m128 *)&center = *(__m128 *)((char *)node + 0x120);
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
