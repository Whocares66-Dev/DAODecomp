#include "Renderer/RenderContext.h"
#include "Renderer/EclipseUmbraCommander.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Renderer/SubmissionQueue.h"
#include "Renderer/TransformDistanceLess.h"
#include "Renderer/NodePositionDistanceLess.h"
#include "Math/Vector4f.h"
#include <algorithm>
#include "CCArea.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include <stdlib.h>
#include "World.h"
#include <math.h>
#include <xmmintrin.h>
#include "ECBase/ECDynArray.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Physics/IPhysicsScene.h"
#include "Math/Sphere.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

template <class T> template <class Pred> void ECBase::ECDynArray<T>::Sort(const Pred &pred)
{
    std::sort(this->begin(), this->end(), pred);
}

// FUNCTION: 0x0045C5E0 ECBase::ECDynArray::Sort
template __declspec(noinline) void ECBase::ECDynArray<Graphics::IRenderableNode *>::Sort<
    Renderer::NodePositionDistanceLess>(const Renderer::NodePositionDistanceLess &);
// FUNCTION: 0x0045C650 ECBase::ECDynArray::Sort
template __declspec(noinline) void ECBase::ECDynArray<Graphics::IRenderableNode *>::Sort<
    Renderer::TransformDistanceLess>(const Renderer::TransformDistanceLess &);

template __declspec(noinline) bool std::vector<Graphics::IRenderableNode *>::empty() const;

namespace Renderer
{
extern SubmissionQueue *g_umbraSubmissionQueue;
}

extern Eclipse::IGraphicsInternal *g_graphics;
extern Renderer::RenderContext g_viewState;

// From src/World/0x0045C7C0_Renderer_EclipseUmbraCommander_FlushQueries.cpp
// FUNCTION: 0x0045C7C0
void Renderer::EclipseUmbraCommander::FlushQueries()
{
    if (flag != 0)
    {
        g_pUmbraRenderer->EndBatch();
        flag = 0;
    }
    if (v1.empty() && v3.empty())
    {
        return;
    }
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    void *node = scene->GetCamera();
    Graphics::ICamera *cam = (Graphics::ICamera *)::Renderer::ResolveCamera(node);
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    cam->GetPosition(&pos.x);
    v1.Sort(::Renderer::TransformDistanceLess(pos));
    v3.Sort(::Renderer::NodePositionDistanceLess(pos));
    ::Renderer::g_umbraSubmissionQueue->Clear();
    ::Renderer::g_umbraSubmissionQueue->AddAll(&v1);
    ::Renderer::g_umbraSubmissionQueue->AddAll(&v3);
    ::Renderer::g_umbraSubmissionQueue->Render(&g_viewState);
    v1.Clear(false);
    v3.Clear(false);
}

extern const bool DAT_00B59409;

// From src/World/0x00684DD0_CCArea_GetNearestObjectsToLocation.cpp
// FUNCTION: 0x00684DD0
ECBase::ECDynArray<unsigned int> CCArea::GetNearestObjectsToLocation(Vector3 *position, int typeMask, int maxCount)
{
    ECBase::ECDynArray<unsigned int> result(0);
    const Math::Vector4f *origin = reinterpret_cast<const Math::Vector4f *>(position);
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    ECBase::ECDynArray<float> distances(0);
    ECBase::ECDynArray<unsigned int> ids(0);
    ids = objectIds;
    unsigned int center;
    float x = origin->x;
    if (FindObjectIndexByX(&center, x))
    {
        int offset = 1;
        int upper = 0, lower = 0;
        while (!upper || !lower)
        {
            int index = static_cast<int>(center) + offset;
            if (index < 0)
            {
                lower = 1;
                offset = abs(offset);
                continue;
            }
            if (index >= static_cast<int>(ids.InlineSize()))
            {
                upper = 1;
                offset = -abs(offset);
                continue;
            }
            const unsigned int id = ids[index];
            const unsigned int key = id;
            if (!result.VectorContains(key))
            {
                CCObject *object;
                if (objects->GetGameObject(id, reinterpret_cast<int *>(&object)) == DAT_00B59409 && object &&
                    (typeMask & (1u << (object->objectType - 1))))
                {
                    Math::Vector4f delta;
                    delta.v = _mm_sub_ps(object->position.v, origin->v);
                    float squared = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
                    float dx = object->position.x - origin->x;
                    if (static_cast<int>(distances.InlineSize()) >= maxCount)
                    {
                        double xDistance = dx;
                        if (xDistance * xDistance > *static_cast<float *>(distances.At(maxCount - 1)))
                        {
                            int step = abs(offset);
                            if (offset > 0)
                            {
                                upper = 1;
                                offset = -step;
                            }
                            else
                            {
                                lower = 1;
                                offset = step;
                            }
                        }
                    }
                    int slot = 0;
                    while (slot < static_cast<int>(distances.size()) && squared >= distances[slot])
                        ++slot;
                    distances.InsertAt(squared, slot);
                    result.InsertAt(key, slot);
                }
            }
            int magnitude = abs(offset);
            if (magnitude % 2 != (offset > 0) || upper || lower)
                offset += offset / magnitude;
            else
                offset = -offset;
        }
    }
    return result;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

__forceinline void PositionXYZ(Vector3 &out, const Math::CollisionOutputParameter &hit)
{
    out.x = hit.volatilePointX;
    out.y = hit.volatilePointY;
    out.z = hit.volatilePointZ;
}

__forceinline unsigned int HitsSize(const ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                    bool &missingStorage)
{
    if (hits.RawFirst())
    {
        missingStorage = false;
        return (unsigned int)(hits.RawLast() - hits.RawFirst());
    }
    missingStorage = true;
    return 0;
}

__forceinline void Add(__m128 *out, const __m128 *__restrict position, const __m128 *__restrict offset)
{
    *out = _mm_add_ps(*position, *offset);
}

extern Math::CollisionOutputParameter g_collisionOutputParameter;

// From src/World/0x006493E0_World_OverlapSphereNearest.cpp
// FUNCTION: 0x006493E0
bool World::OverlapSphereNearest(HitResult *outPos, const void *center, float radius, unsigned int mask)
{
    const Math::Vector4f *centre = (const Math::Vector4f *)center;
    Physics::IPhysicsScene *scene = CurrentScene();
    if (scene)
    {
        struct SphereQuery
        {
            ECBase::ECDynArray<Math::CollisionOutputParameter> hits;
            Math::Vector4f delta;
            __forceinline SphereQuery() : hits(0)
            {
            }
            __forceinline ~SphereQuery()
            {
            }
        } query;
        ECBase::ECDynArray<Math::CollisionOutputParameter> &hits = query.hits;
        Math::Vector4f &delta = query.delta;
        if (scene->OverlapSphere(&hits, &centre->x, radius, mask, 0))
        {
            Math::CollisionOutputParameter *firstHit =
                hits.InlineSize() != 0 ? &hits.CheckedAt(0) : &g_collisionOutputParameter;
            Vector3 tmp;
            Math::Vector4f position, candidatePoint, normal;
            float bestDistance;
            tmp.x = firstHit->pointX;
            tmp.y = firstHit->pointY;
            tmp.z = firstHit->pointZ;
            reinterpret_cast<Vector3 *>(&delta)->CopyXYZ(&tmp);
            bestDistance = Math::Vector4f::Distance(delta, *centre);

            unsigned int nearest = 0;
            unsigned int i = 1;
            bool missingStorage;
            while (i < HitsSize(hits, missingStorage))
            {
                Math::CollisionOutputParameter *candidate =
                    i < hits.InlineSize() ? &hits.CheckedAt(i) : &g_collisionOutputParameter;
                PositionXYZ(tmp, *candidate);
                reinterpret_cast<Vector3 *>(&candidatePoint)->CopyXYZ(&tmp);
                delta.v = _mm_sub_ps(candidatePoint.v, centre->v);
                float distance = (float)sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
                if (distance < bestDistance)
                {
                    nearest = i;
                    bestDistance = distance;
                }
                ++i;
            }

            Math::CollisionOutputParameter *hit =
                !missingStorage && nearest < (unsigned int)(hits.RawLast() - hits.RawFirst())
                    ? hits.RawFirst() + nearest
                    : &g_collisionOutputParameter;
            tmp.x = hit->pointX;
            tmp.y = hit->pointY;
            tmp.z = hit->pointZ;
            reinterpret_cast<Vector3 *>(&position)->CopyXYZ(&tmp);
            tmp.x = hit->normalX;
            tmp.y = hit->normalY;
            tmp.z = hit->normalZ;
            reinterpret_cast<Vector3 *>(&normal)->CopyXYZ(&tmp);
            query.delta.Vector4f::Vector4f(normal.x * radius, normal.y * radius, normal.z * radius);
            *(__m128 *)outPos = _mm_add_ps(position.v, query.delta.v);
            ClassifyHit(outPos, hit);
            outPos->isWalkable = (char)(~((unsigned int)hit->volatileCollisionMask >> 24) & 1);
            return true;
        }
    }
    return false;
}

// From src/World/0x00686F70_CCArea_SpatialQuerySphere.cpp
// FUNCTION: 0x00686F70
std::vector<CreatureTreeEntry> *CCArea::SpatialQuerySphere(int unused, Math::Sphere *sphere)
{
    queryResult.Clear(false);
    if (creatureTree != 0)
    {
        queryLeavesTested = 0;
        queryBranchesVisited = 0;
        queryLeavesRejected = 0;
        queryBranchesCulled = 0;
        float r = sphere->radius;
        float r2 = r * r;
        SpatialQueryNode(static_cast<IKDNode *>(creatureTree), &queryResult, reinterpret_cast<RoomMask *>(unused),
                         &sphere->center, r2);
    }
    return &queryResult;
}
