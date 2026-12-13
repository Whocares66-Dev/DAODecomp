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
#include "Graphics.h"
#include "Renderer/IGenericMeshFrustumCuller.h"
#include "Math/AABB.h"
#include "Math/Matrix4x4f.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Renderer/ICuller.h"

extern Eclipse::IGraphicsInternal *g_graphics;

template <typename Vector> static inline float Dot3(const Math::Vector4f &a, const Vector &b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

inline float Dot(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.z * b.z + (a.x * b.x + a.y * b.y);
}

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

// FUNCTION: 0x00A23FA0 Renderer::ICuller::`scalar deleting destructor'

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

// FUNCTION: 0x00A24140 Renderer::IGenericMeshFrustumCuller::`scalar deleting destructor'

// From
// src/Rendering/0x00A24160_Renderer_CShadowCasterCuller_CShadowCasterCuller.cpp
// FUNCTION: 0x00A24160
Renderer::CShadowCasterCuller::CShadowCasterCuller()
    : IGenericMeshFrustumCuller(1), sunDirection(0.0f, 0.0f, 0.0f), anchorPosition(0.0f, 0.0f, 0.0f)
{
    terrainCategoryMask = Graphics::ParseMaterialCategories(L"terrain");
}

// FUNCTION: 0x00A241F0 Renderer::CShadowCasterCuller::`scalar deleting destructor'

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
    const bool perspective = camera->IsPerspective();
    isPerspective = perspective;
    if (perspective)
    {
        camera->GetPosition(&cameraPosition.x);
        Math::Vector4f &forward = cameraForward;
        camera->GetForward(&forward.x);
        Math::Vector4f &right = cameraRight;
        camera->GetRight(&right.x);

        Math::Vector4f up;
        up.x = right.y * forward.z - right.z * forward.y;
        up.y = right.z * forward.x - right.x * forward.z;
        up.z = right.x * forward.y - right.y * forward.x;
        cameraUp.v = up.v;

        const float halfFov = camera->GetFieldOfView() * 0.5;
        const float aspect = camera->GetAspectRatio();
        const float cosH = cos(halfFov);
        secSideHigh = 1.0 / cosH;
        const float halfWide = aspect * halfFov;
        const float cosW = cos(halfWide);
        secSideWide = 1.0 / cosW;
        const float tanH = tan(halfFov);
        tanSideHigh = tanH;
        tanSideWide = tanH * aspect;
        nearDistance = camera->GetNear();
        farDistance = camera->GetFar();
    }
    camera->GetFrustumPlanes(frustumPlanes);
    Math::AABB &vol = volume;
    vol.min.x = 1.0e33f;
    vol.min.y = 1.0e33f;
    vol.min.z = 1.0e33f;
    vol.UpdateCenter();
    vol.max.x = -1.0e33f;
    vol.max.y = -1.0e33f;
    vol.max.z = -1.0e33f;
    vol.UpdateCenter();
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
            if (!TestSphere(&center, radius))
                return false;
        }
        return true;
    }
    return false;
}

static inline double FrustumExtent(float tangent, float forward, float secant, float radius)
{
    const float halfExtent = tangent * forward;
    const float margin = secant * radius;
    return halfExtent + margin;
}

// From
// src/Rendering/0x00A24500_Renderer_IGenericMeshFrustumCuller_TestSphere.cpp
// FUNCTION: 0x00A24500
bool Renderer::IGenericMeshFrustumCuller::TestSphere(const Math::Vector4f *center, float radius)
{
    if (isPerspective)
    {
        Math::Vector4f dq(_mm_sub_ps(center->v, cameraPosition.v));
        float fwd = Dot(cameraForward, dq);
        if (fwd > radius + farDistance || fwd < nearDistance - radius)
            return false;
        float r = Dot3(cameraRight, dq);
        r = fabsf(r);
        if (r > FrustumExtent(tanSideWide, fwd, secSideWide, radius))
            return false;
        float u = fabsf(Dot3(cameraUp, dq));
        if (u > FrustumExtent(tanSideHigh, fwd, secSideHigh, radius))
            return false;
    }
    else
    {
        unsigned int i = 0;
        do
        {
            float v = Dot(frustumPlanes[i].normal, *center) + frustumPlanes[i].normal.w;
            if (v <= -radius)
                return false;
            ++i;
        } while (i < 6);
    }
    return true;
}

// From src/Rendering/0x00A246D0_Renderer_CShadowCasterCuller_SetCamera.cpp
// FUNCTION: 0x00A246D0
void Renderer::CShadowCasterCuller::SetCamera(ICameraInternal *camera)
{
    IGenericMeshFrustumCuller::SetCamera(camera);
    Math::Vector4f local(0.0f, 0.0f, 0.0f, 1.0f);
    Math::Vector4f out;
    LightManagerDefault *mgr = static_cast<LightManagerDefault *>(g_graphics->GetCurrentScene()->GetManager(1));
    if (mgr != 0)
    {
        mgr->GetShadowDirection(&local.x);
    }
    local = *Math::Vector4f::NormalizedXYZ(&out, &local);
    sunDirection.x = local.x;
    sunDirection.y = local.y;
    sunDirection.z = local.z;
    float t = camera->GetFar() * s_farPlaneScale;
    rangeSquared = t * t;
    sweepLimit = s_defaultCasterDistance;
    camera->GetPosition(&anchorPosition.x);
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
bool Renderer::CShadowCasterCuller::SweepSphereAgainstPlane(float *outLo, float *outHi, int plane,
                                                            const Math::Vector4f *point, float radius)
{
    float dot = Dot3(frustumPlanes[plane].normal, sunDirection);
    float d0 = Dot3(frustumPlanes[plane].normal, *point);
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
    *outLo = t1 < t2 ? t1 : t2;
    *outHi = t1 > t2 ? t1 : t2;
    return true;
}

// From src/Rendering/0x00A24930_Renderer_IGenericMeshFrustumCuller_TestNode.cpp
// FUNCTION: 0x00A24930
bool Renderer::IGenericMeshFrustumCuller::TestNode(Graphics::IRenderableNode *const renderableInterface)
{
    Math::Vector4f c(0.0f, 0.0f, 0.0f);
    Math::Vector4f v, out;
    Math::Matrix4x4f rows;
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
            Math::Matrix4x4f *m = node->GetWorldMatrix();
            rows.row[0] = m->row[0];
            v.x = sphere.center.x;
            rows.row[1] = m->row[1];
            v.y = sphere.center.y;
            rows.row[2] = m->row[2];
            v.z = sphere.center.z;
            v.w = 1.0f;
            rows.row[3] = m->row[3];
            c.NormalizedW(*Math::Matrix4x4f::MultiplyVector4(&out, rows, v));
            return TestSphere(&c, sphere.radius) != 0;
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
            return TestSphere(&forest->bounds.center, radius);
        }
        return false;
    }
    if (kind == 10)
    {
        GraphicsStructures::ObjectNodeCloth *cloth =
            static_cast<GraphicsStructures::ObjectNodeCloth *>(renderableInterface);
        Math::Sphere *bounds = cloth->GetClothBounds();
        float radius = bounds->radius;
        if (!TestSphere(&bounds->center, radius))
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
bool Renderer::CShadowCasterCuller::IsSphereReachable(const Math::Vector4f *center, float radius)
{
    Math::Vector4f d(_mm_sub_ps(center->v, anchorPosition.v));
    float dist = (d.y * d.y + d.x * d.x) + d.z * d.z;
    if (!(dist > rangeSquared))
    {
        if (!IGenericMeshFrustumCuller::TestSphere(center, radius))
        {
            int plane = 0;
            Math::Vector4f p;
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = 0.0f;
            do
            {
                float entryTime;
                float exitTime;
                if (SweepSphereAgainstPlane(&entryTime, &exitTime, plane, center, radius))
                {
                    float t = -1.0f;
                    if (entryTime >= 0.0f && entryTime < sweepLimit)
                    {
                        t = entryTime;
                    }
                    if (exitTime >= 0.0f && exitTime < sweepLimit)
                    {
                        t = exitTime;
                    }
                    if (t >= 0.0f)
                    {
                        p.x = sunDirection.x * t + center->x;
                        p.y = sunDirection.y * t + center->y;
                        p.z = t * sunDirection.z + center->z;
                        float r2 = radius * 1.1f;
                        if (IGenericMeshFrustumCuller::TestSphere(&p, r2))
                        {
                            return true;
                        }
                    }
                }
                ++plane;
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
bool Renderer::CShadowCasterCuller::TestSphere(const Math::Vector4f *center, float radius)
{
    bool reachable = IsSphereReachable(center, radius);
    if (reachable)
    {
        Math::Vector4f lo;
        lo.x = center->x - radius;
        lo.y = center->y - radius;
        lo.z = center->z - radius;
        Math::Vector4f hi;
        hi.x = center->x + radius;
        hi.y = center->y + radius;
        hi.z = center->z + radius;
        volume.Merge(&lo, &hi);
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
        Math::Vector4f center;
        float radius;
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
        if (object->GetWorldBoundingSphere(&center, &radius))
        {
            if (!IsSphereReachable(&center, radius))
            {
                return false;
            }
            if (!MatchesCategory(static_cast<GraphicsStructures::Object *>(object)))
            {
                Math::Vector4f b;
                Math::Vector4f a;
                b.x = 0.0f;
                b.y = 0.0f;
                b.z = 0.0f;
                a.x = 0.0f;
                a.y = 0.0f;
                a.z = 0.0f;
                static_cast<GraphicsStructures::Object *>(object->GetAnimatable())->GetBounds(&b.x, &a.x, true);
                volume.Merge(&b, &a);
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
    Math::Vector4f minv(0.0f, 0.0f, 0.0f), maxv(0.0f, 0.0f, 0.0f);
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
                Math::Matrix4x4f *m = object->GetWorldMatrix();
                Math::Vector4f v, out;
                Math::Matrix4x4f rows;
                rows.row[0] = m->row[0];
                v.x = sphere.center.x;
                rows.row[1] = m->row[1];
                v.y = sphere.center.y;
                rows.row[2] = m->row[2];
                v.z = sphere.center.z;
                v.w = 1.0f;
                rows.row[3] = m->row[3];
                center.NormalizedW(*Math::Matrix4x4f::MultiplyVector4(&out, rows, v));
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
        center.v = forest->bounds.center.v;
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
    result = IsSphereReachable(&center, radius);
    if (merge && result)
        volume.Merge(&minv, &maxv);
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
void Renderer::IGenericMeshFrustumCuller::FilterNodes(std::vector<Graphics::IRenderableNode *> *inputList,
                                                      std::vector<Graphics::IRenderableNode *> *outputList)
{
    int n = inputList->size();
    if (n != 0)
    {
        Graphics::IRenderableNode **p = inputList->size() ? &*inputList->begin() : 0;
        for (int i = 0; i < n; ++i, ++p)
        {
            if (TestNode(*p))
                outputList->push_back(*p);
        }
    }
}

// From
// src/Rendering/0x00A251C0_Renderer_IGenericMeshFrustumCuller_FilterObjects.cpp
// FUNCTION: 0x00A251C0
void Renderer::IGenericMeshFrustumCuller::FilterObjects(std::vector<Graphics::IRenderable *> *inputList,
                                                        std::vector<Graphics::IRenderable *> *outputList)
{
    unsigned int count = inputList->size();
    Graphics::IRenderable **p = inputList->size() ? &*inputList->begin() : 0;
    for (; count > 0; --count)
    {
        if (TestObject(*p))
            outputList->push_back(*p);
        ++p;
    }
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Renderer::IGenericMeshFrustumCuller::vf04()
{
}
