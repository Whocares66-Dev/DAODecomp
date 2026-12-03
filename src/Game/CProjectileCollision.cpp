#include "CProjectile.h"
#include "ProjectileCache.h"
#include "CClientExoApp.h"
#include "World.h"
#include "Math/Vector3f.h"

extern ProjectileCache g_projectileCache;
template __declspec(noinline) void std::vector<unsigned int>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}
template __declspec(noinline) bool std::vector<unsigned int>::empty() const;

static __forceinline const float *RayEnd(Math::Vector4f &end, const Math::Vector4f &offset, const Math::Vector4f &to)
{
    end.v = _mm_add_ps(offset.v, to.v);
    return &end.x;
}

static __forceinline const float *Coordinates(const Vector3f &v)
{
    return &v.x;
}

static __forceinline Vector3f ScaleDirection(const Vector3f &v, float width)
{
    return Vector3f(v.x * width, v.y * width, v.z * width);
}

// FUNCTION: 0x007E8C10
bool CProjectile::SweepCollision(Math::Vector4f *outHitPoint, unsigned int *outHitObject, Math::Vector4f *from,
                                 Math::Vector4f *to)
{
    int row = projectileRow;
    if (static_cast<ProjectileCache::ProjectileEntry *>(g_projectileCache.GetEntry(row))->staticCollisions &&
        !IsInsideCasterSpace())
    {
        World::HitResult hit;
        World *staticWorld = g_clientExoApp->world;
        if (staticWorld->RaycastClosest(&hit, &from->x, &to->x, 0x1024) == true)
        {
            outHitPoint->v = _mm_load_ps(&hit.positionX);
            if (hit.type == 1)
            {
                PlaySurfaceHitSound(&hit);
                return true;
            }
            if (hit.type == 2 && hit.id != targetId && hit.id != casterId)
            {
                *outHitObject = hit.id;
                return true;
            }
        }
    }

    row = projectileRow;
    if (static_cast<ProjectileCache::ProjectileEntry *>(g_projectileCache.GetEntry(row))->dynamicCollisions)
    {
        struct RayHits
        {
            ECBase::ECDynArray<unsigned int> ids;
            Math::Vector4f end;
        } query;
        ECBase::ECDynArray<unsigned int> &ids = query.ids;
        World *centerWorld = g_clientExoApp->world;
        centerWorld->RaycastObjectIds(&ids, &from->x, &to->x, 0x20002);
        if (modelWidth > 0.1f)
        {
            const Vector3f dir = Vector3::Normalized(Vector3f(to->v) - Vector3f(from->v));
            const Vector3f &(*const unitZ)() = &Vector3f::UnitZ;
            const Vector3f &up = unitZ();
            const Vector3f side = Vector3::Normalized(
                Vector3f(up.z * dir.y - up.y * dir.z, up.x * dir.z - up.z * dir.x, up.y * dir.x - up.x * dir.y));
            g_clientExoApp->world->RaycastObjectIds(
                &ids, Coordinates(Vector3f(from->v) + ScaleDirection(side, modelWidth)),
                RayEnd(query.end, Math::Vector4f(ScaleDirection(side, modelWidth).simd), *to), 0x20002);
            g_clientExoApp->world->RaycastObjectIds(
                &ids, Coordinates(Vector3f(from->v) + ScaleDirection(-side, modelWidth)),
                RayEnd(query.end, Math::Vector4f(ScaleDirection(-side, modelWidth).simd), *to), 0x20002);
        }

        for (unsigned int i = 0; i < reportedObjects.InlineSize(); ++i)
            ids.RemoveValue(reportedObjects[i]);
        const unsigned int &target = targetId;
        ids.RemoveValue(target);
        const unsigned int &caster = casterId;
        ids.RemoveValue(caster);
        const bool found = !ids.empty();
        if (found)
            RaiseImpact(&ids);
        for (unsigned int j = 0; j < ids.InlineSize(); ++j)
            reportedObjects.push_back(ids[j]);
    }
    return false;
}
