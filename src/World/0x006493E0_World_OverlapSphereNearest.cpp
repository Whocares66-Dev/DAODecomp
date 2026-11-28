#include "World.h"
#include <math.h>
#include <xmmintrin.h>
#include "ECBase/ECDynArray.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Physics/IPhysicsScene.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

__forceinline void PositionXYZ(Vector3 &out, const Math::CollisionOutputParameter &hit)
{
    out.x = hit.unk8;
    out.y = hit.unkC;
    out.z = hit.unk10;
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
            tmp.x = firstHit->f8;
            tmp.y = firstHit->fC;
            tmp.z = firstHit->f10;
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
            tmp.x = hit->f8;
            tmp.y = hit->fC;
            tmp.z = hit->f10;
            reinterpret_cast<Vector3 *>(&position)->CopyXYZ(&tmp);
            tmp.x = hit->f14;
            tmp.y = hit->f18;
            tmp.z = hit->f1C;
            reinterpret_cast<Vector3 *>(&normal)->CopyXYZ(&tmp);
            query.delta.Vector4f::Vector4f(normal.x * radius, normal.y * radius, normal.z * radius);
            *(__m128 *)outPos = _mm_add_ps(position.v, query.delta.v);
            ClassifyHit(outPos, hit);
            outPos->unk18 = (char)(~((unsigned int)hit->unk20 >> 24) & 1);
            return true;
        }
    }
    return false;
}
