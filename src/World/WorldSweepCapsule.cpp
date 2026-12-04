#include "World.h"
#include "ECBase/ECDynArray.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Physics/IPhysicsScene.h"
#include "World/HitResult.h"
#include <math.h>
#include <xmmintrin.h>

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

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

template <> __forceinline ECBase::ECDynArray<Math::CollisionOutputParameter>::~ECDynArray()
{
}

extern Math::CollisionOutputParameter g_collisionOutputParameter;

static __forceinline Math::CollisionOutputParameter &HitAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                           unsigned int index)
{
    if (index < hits.InlineSize())
        return hits.CheckedAt(index);
    return g_collisionOutputParameter;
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
