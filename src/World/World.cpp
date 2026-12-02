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
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Physics/IPhysicsScene.h"
#include "Stub.h"
#include "World/HitResult.h"
#include <math.h>
#include <new>
#include <xmmintrin.h>

extern Eclipse::IGraphicsInternal *g_graphics;

// Use the template-view storage for the unaligned orientation between field
// reads.
__forceinline void *operator new(size_t, Gff4::TemplateView *storage)
{
    return storage;
}

// The constructor and destructor are inline in the exe's callers.
inline Math::CollisionOutputParameter::~CollisionOutputParameter()
{
}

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

template <> bool std::vector<Math::CollisionOutputParameter>::empty() const;
template <> void std::vector<unsigned int>::push_back(const unsigned int &);
template <> std::vector<Math::CollisionOutputParameter>::~vector();
template <> __forceinline ECBase::ECDynArray<Math::CollisionOutputParameter>::~ECDynArray()
{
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
    unk18 = 0;
    unk1C = 0;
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
        Math::CollisionOutputParameter hit(0);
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
            out->unk18 = (char)(~((unsigned int)hit.collisionMask >> 0x18) & 1);
            out->ownerSimulatable = reinterpret_cast<Physics::ISimulatable *>(hit.ownerSimulatable);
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
    Math::CollisionOutputParameter out(0);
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

// FUNCTION: 0x0070B1A0
int __cdecl World::CompareHitsByCameraDistance(const void *a, const void *b)
{
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(reinterpret_cast<Stub *>(scene)->GetDword_0xC0());
    if (camera != 0)
    {
        Math::Vector4f position(0.0f, 0.0f, 0.0f);
        camera->GetPosition(&position.x);
        float d1 = DistanceSquared(*static_cast<const Math::Vector4f *>(a), position);
        float d2 = DistanceSquared(*static_cast<const Math::Vector4f *>(b), position);
        if (d1 < d2)
        {
            return -1;
        }
        if (d2 < d1)
        {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x007C4E20
float __cdecl World::DistanceToCamera(CCObject *object, ...)
{
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(reinterpret_cast<Stub *>(scene)->GetDword_0xC0());
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    camera->GetPosition(&position.x);
    return sqrtf(DistanceSquared(object->position, position));
}

// FUNCTION: 0x007C4EB0
int __cdecl World::ObjectScreenX(CCObject *object)
{
    int x = 0;
    int y = 0;
    char inFront = 0;
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(reinterpret_cast<Stub *>(scene)->GetDword_0xC0());
    camera->ProjectToScreenInt(
        ProjectablePosition(Math::Vector4f(object->position.x, object->position.y, object->position.z, 1.0f)), &x, &y,
        &inFront);
    return x;
}

// FUNCTION: 0x00A288E0
void IRoomLayout::ReadScatterObject(Gff4::StructReader *reader, EC::ModelPlacement *placement)
{
    Gff4::TemplateView view;
    placement->objectParams.unk38 = -1;
    const wchar_t *fallback = 0;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0xD2D);
    placement->objectParams.name.Assign(static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback)));
    placement->transform.positionX = 0.0f;
    placement->transform.positionY = 0.0f;
    placement->transform.positionZ = 0.0f;
    Math::VectorUA4f *orientation = new (&view) Math::VectorUA4f(true);
    placement->transform.orientationX = orientation->x;
    placement->transform.orientationY = orientation->y;
    placement->transform.orientationZ = orientation->z;
    fallback = 0;
    placement->transform.orientationW = orientation->w;
    field = reader->GetTemplateView(&view)->FindFieldById(0xD2E);
    placement->objectParams.word.Assign(static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback)));
    placement->objectParams.pool.Assign(L"-1");
}

#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Physics/IPhysicsScene.h"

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
        ClassifyHit(reinterpret_cast<HitResult *>(&result), &hit);
        result.ownerSimulatable = reinterpret_cast<Physics::ISimulatable *>(hit.ownerSimulatable);
        result.objectId = hit.objectId;
        result.unk1C = 0;
        result.isWalkable = static_cast<unsigned char>(~(hit.collisionMask >> 24) & 1);
        result.collisionFlags = hit.collisionMask;
        result.soundMaterial = hit.soundMaterial;
        if (++count >= capacity)
            break;
    }

    g_raycastResults.Clear(false);
    return count;
}
