// The original translation unit of the object 0x00648B10..0x00649990 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "World.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "EC/ModelPlacement.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Gff4/StructReader.h"
#include "Graphics/ISceneInstance.h"
#include "IRoomLayout.h"
#include "MapWithDescriptor.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Physics/IPhysicsScene.h"
#include "World/HitResult.h"
#include <math.h>
#include <new>
#include <xmmintrin.h>
#include "ECBase/ECDynArray.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

extern Eclipse::IGraphicsInternal *g_graphics;

// Use the template-view storage for the unaligned orientation between field
// reads.
__forceinline void *operator new(size_t, Gff4::TemplateView *storage)
{
    return storage;
}

static __forceinline bool HasBit(unsigned int flags, unsigned int bit)
{
    return ((flags >> bit) & 1) ? true : false;
}

static __forceinline float DistanceSquared(const Math::Vector4f &point, const Math::Vector4f &camera)
{
    Math::Vector4f delta;
    delta.v = _mm_sub_ps(point.v, camera.v);
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
}

static __forceinline float *ProjectablePosition(const Math::Vector4f &position)
{
    return const_cast<float *>(&position.x);
}

template __declspec(noinline) bool std::vector<Math::CollisionOutputParameter>::empty() const;

inline Math::CollisionOutputParameter::CollisionOutputParameter(void *)
{
    pointX = 0.0f;
    pointY = 0.0f;
    physicsActor = 0;
    pointZ = 0.0f;
    collisionMask = 0;
    normalX = 0.0f;
    ownerSimulatable = 0;
    normalY = 0.0f;
    objectId = -1;
    i2C = 0;
    normalZ = 1.0f;
    const_cast<int &>(volatileWrittenFields) = 0;
    roomId = -1;
    soundMaterial = -1;
    f30 = 0.0f;
}

extern Math::CollisionOutputParameter g_collisionOutputParameter;

static __forceinline Math::CollisionOutputParameter &HitAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                           unsigned int index)
{
    if (index < hits.InlineSize())
        return hits.CheckedAt(index);
    return g_collisionOutputParameter;
}

// FUNCTION: 0x00648B10
World::HitResult::HitResult()
{
    float zero = 0.0f;
    positionX = zero;
    positionY = zero;
    type = 0;
    positionZ = zero;
    id = -1;
    isWalkable = 0;
    reserved1C = 0;
}

// FUNCTION: 0x00648B30
Physics::IPhysicsScene *World::CurrentScene()
{
    Physics::IPhysicsScene *result = 0;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        CCArea *area = module->CurrentArea();
        if (area != 0)
        {
            Graphics::ISceneInstance *scene = area->scene;
            if (scene != 0)
            {
                result = static_cast<Physics::IPhysicsScene *>(scene->GetPhysicsScene(0));
            }
        }
    }
    return result;
}

// FUNCTION: 0x00648B70
// Exe quirk: when a hit matches neither branch, out->type is left untouched (retaining whatever the
// caller's buffer already held).
void World::ClassifyHit(HitResult *out, Math::CollisionOutputParameter *hit)
{
    unsigned int flags = hit->collisionMask;
    if (!(flags & 3) && !(flags & 0x20000) && !HasBit(flags, 2))
    {
        if (HasBit(flags, 5) || HasBit(flags, 3))
        {
            out->type = 1;
        }
    }
    else if (hit->objectId != -1)
    {
        out->type = 2;
        out->id = hit->objectId;
    }
}

// FUNCTION: 0x00648BD0
void World::CollectRayHits(void *hits, const float *from, const float *to, unsigned int mask, bool flag)
{
    Physics::IPhysicsScene *scene = CurrentScene();
    if (scene != 0)
    {
        scene->RaycastAllSegment(hits, from, to, mask, 0, flag);
    }
}

// FUNCTION: 0x00648C00
void World::OverlapSphere(void *hits, const float *center, float radius, unsigned int mask)
{
    Physics::IPhysicsScene *scene = CurrentScene();
    if (scene != 0)
    {
        scene->OverlapSphere(hits, center, radius, mask, 0);
    }
}

// FUNCTION: 0x00648C60
bool World::RaycastClosest(HitResult *out, const float *from, const float *to, unsigned int mask)
{
    Physics::IPhysicsScene *scene = CurrentScene();
    if (scene != 0)
    {
        Math::CollisionOutputParameter hit((Math::CollisionOutputParameter::ZeroInitTag()));
        Math::Vector4f point;
        Vector3 tmp;
        char hitOk = scene->RaycastClosestSegment(&hit, from, to, mask, false);
        if (hitOk != 0)
        {
            tmp.x = hit.pointX;
            tmp.y = hit.pointY;
            tmp.z = hit.pointZ;
            reinterpret_cast<Vector3 *>(&point)->CopyXYZ(&tmp);
            *(__m128 *)out = point.v;
            ClassifyHit(out, &hit);
            out->isWalkable = (char)(~((unsigned int)hit.collisionMask >> 0x18) & 1);
            out->ownerSimulatable = hit.ownerSimulatable;
            out->flags = hit.collisionMask;
            out->soundMaterial = hit.soundMaterial;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00648DA0
bool World::IsRayClear(const void *from, const void *to, unsigned int mask, float radius)
{
    Physics::IPhysicsScene *scene = CurrentScene();
    if (scene == 0)
    {
        return false;
    }
    Math::CollisionOutputParameter out((Math::CollisionOutputParameter::ZeroInitTag()));
    bool hit = scene->RaycastClosestSegment(&out, static_cast<const float *>(from), static_cast<const float *>(to),
                                            mask, false);
    return !hit;
}

// FUNCTION: 0x00648FC0
void World::RaycastObjectIds(void *ids, const float *from, const float *to, unsigned int mask)
{
    Physics::IPhysicsScene *scene = CurrentScene();
    if (scene != 0)
    {
        ECBase::ECDynArray<Math::CollisionOutputParameter> hits(0);
        scene->RaycastAllSegment(&hits, from, to, mask, 0, false);
        if (!hits.empty())
        {
            ECBase::ECDynArray<unsigned int> *result = static_cast<ECBase::ECDynArray<unsigned int> *>(ids);
            for (unsigned int i = 0; i < hits.InlineSize(); ++i)
            {
                unsigned int id = hits[i].objectId;
                if (result->IndexOf(id) == -1)
                    result->push_back(id);
            }
        }
    }
}

// FUNCTION: 0x006490B0
bool World::SweepCapsuleNearest(HitResult *out, const void *from, const void *to, float radius, unsigned int mask,
                                int mode)
{
    Physics::IPhysicsScene *scene = CurrentScene();
    if (scene != 0)
    {
        ECBase::ECDynArray<Math::CollisionOutputParameter> hits(0);
        if (scene->SweepCapsule(&hits, static_cast<const float *>(from), static_cast<const float *>(to), radius, mask,
                                0))
        {
            const Math::Vector4f &origin = *static_cast<const Math::Vector4f *>(from);
            unsigned int bestIndex = 0;
            float bestDistance;
            {
                Math::CollisionOutputParameter &hit = HitAt(hits, 0);
                Math::Vector4f position;
                Vector3 xyz;
                xyz.x = hit.pointX;
                xyz.y = hit.pointY;
                xyz.z = hit.pointZ;
                reinterpret_cast<Vector3 *>(&position)->CopyXYZ(&xyz);
                bestDistance = Math::Vector4f::Distance(position, origin);
            }
            for (unsigned int i = 1; i < hits.InlineSize(); ++i)
            {
                Math::CollisionOutputParameter &hit = HitAt(hits, i);
                Math::Vector4f position;
                Vector3 xyz;
                xyz.x = hit.pointX;
                xyz.y = hit.pointY;
                xyz.z = hit.pointZ;
                reinterpret_cast<Vector3 *>(&position)->CopyXYZ(&xyz);
                Math::Vector4f delta;
                delta.v = _mm_sub_ps(position.v, origin.v);
                float dx = delta.x, dy = delta.y, dz = delta.z;
                float distance = sqrtf(dy * dy + dx * dx + dz * dz);
                if ((mode == 0 && distance < bestDistance) || (mode == 1 && distance > bestDistance))
                {
                    bestIndex = i;
                    bestDistance = distance;
                }
            }
            Math::CollisionOutputParameter &hit = HitAt(hits, bestIndex);
            Math::Vector4f position;
            Math::Vector4f normal;
            {
                Vector3 xyz;
                xyz.x = hit.pointX;
                xyz.y = hit.pointY;
                xyz.z = hit.pointZ;
                reinterpret_cast<Vector3 *>(&position)->CopyXYZ(&xyz);
            }
            {
                Vector3 xyz;
                xyz.x = hit.normalX;
                xyz.y = hit.normalY;
                xyz.z = hit.normalZ;
                reinterpret_cast<Vector3 *>(&normal)->CopyXYZ(&xyz);
            }
            if (position.x == position.x && normal.x == normal.x)
            {
                Math::Vector4f offset(normal.x * radius, normal.y * radius, normal.z * radius);
                *reinterpret_cast<__m128 *>(out) = _mm_add_ps(position.v, offset.v);
                ClassifyHit(out, &hit);
                unsigned int flags = hit.collisionMask;
                out->isWalkable = static_cast<char>(~(flags >> 24) & 1);
                return true;
            }
        }
    }
    return false;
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

// FUNCTION: 0x006497A0
int World::Raycast(RaycastHit *results, int maxHits, Math::Vector4f *from, Math::Vector4f *dir, int mask, bool flag,
                   Physics::IPhysicsScene *scene)
{
    const unsigned capacity = static_cast<unsigned>(maxHits);
    unsigned count = 0;
    if (!scene)
    {
        scene = CurrentScene();
        if (!scene)
            return 0;
    }

    static ECBase::ECDynArray<Math::CollisionOutputParameter> g_raycastResults(0);
    g_raycastResults.Reserve(32);
    if (flag)
        mask |= 0x20000;
    scene->RaycastAllRay(&g_raycastResults, &from->x, &dir->x, mask, 0);

    for (unsigned i = 0; i < g_raycastResults.size(); ++i)
    {
        Math::CollisionOutputParameter &hit = g_raycastResults[i];

        bool duplicate = false;
        for (unsigned j = 0; j < count; ++j)
        {
            const RaycastHit &prior = results[j];
            if (prior.objectId != -1 && hit.objectId == prior.objectId &&
                (!flag || (!(hit.collisionMask & 0x20000) && !(prior.collisionFlags & 0x20000))))
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
            continue;

        RaycastHit &result = results[count];
        Math::Vector4f position;
        Vector3 xyz;
        xyz.x = hit.pointX;
        xyz.y = hit.pointY;
        xyz.z = hit.pointZ;
        reinterpret_cast<Vector3 *>(&position)->CopyXYZ(&xyz);
        result.position.v = position.v;
        // Exe quirk: results[count].type is not cleared before ClassifyHit, so an unclassified hit
        // inherits whatever type the caller's buffer held from an earlier ray.
        ClassifyHit(reinterpret_cast<HitResult *>(&result), &hit);
        result.ownerSimulatable = hit.ownerSimulatable;
        result.objectId = hit.objectId;
        result.reserved1C = 0;
        result.isWalkable = static_cast<unsigned char>(~(hit.collisionMask >> 24) & 1);
        result.collisionFlags = hit.collisionMask;
        result.soundMaterial = hit.soundMaterial;
        if (++count >= capacity)
            break;
    }

    g_raycastResults.Clear(false);
    return count;
}

MapWithDescriptor DAT_00c347c4((LocString()));
MapWithDescriptor DAT_00c347fc((LocString()));
MapWithDescriptor DAT_00c34834((LocString()));
MapWithDescriptor DAT_00c3486c((LocString()));

// FUNCTION: 0x00AD0B50 `dynamic initializer for 'DAT_00c347c4''
// FUNCTION: 0x00AD0B80 `dynamic initializer for 'DAT_00c347fc''
// FUNCTION: 0x00AD0BB0 `dynamic initializer for 'DAT_00c34834''
// FUNCTION: 0x00AD0BE0 `dynamic initializer for 'DAT_00c3486c''
// FUNCTION: 0x00AD6CF0 `World::Raycast'::`7'::`dynamic atexit destructor for 'g_raycastResults''
// FUNCTION: 0x00AD6D00 `dynamic atexit destructor for 'DAT_00c347c4''
// FUNCTION: 0x00AD6D10 `dynamic atexit destructor for 'DAT_00c347fc''
// FUNCTION: 0x00AD6D20 `dynamic atexit destructor for 'DAT_00c34834''
// FUNCTION: 0x00AD6D30 `dynamic atexit destructor for 'DAT_00c3486c''
