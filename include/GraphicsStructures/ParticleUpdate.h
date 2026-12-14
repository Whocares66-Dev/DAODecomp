#pragma once
#include "GraphicsStructures/Array.h"
#include "Math/Vector3f.h"
#include "Physics/PhysicsActor.h"
#include "dao_x87.h"
#include <string.h>

namespace GraphicsStructures
{
// MeshParticle and SpriteParticle have empty destructors. Both emitters copy the last slot over
// the expired particle before calling its destructor. The caller then shrinks the array.
template <class T> inline void ReplaceParticleWithLast(Array<T> &particles, unsigned int index, unsigned int last)
{
    if (index != last)
    {
        memcpy(&particles[index], &particles[last], sizeof(T));
    }
    particles[index].~T();
}

inline unsigned int ConsumeSpawnCount(float &accumulator)
{
    const unsigned int count = DAO_FloatToInt(accumulator);
    accumulator -= count;
    return count;
}

// Interior samples keep the existing direction. Surface samples supply a new normal.
inline void SampleAttachmentPoint(Physics::PhysicsActor &actor, const Physics::ShapeRef &shape, bool onSurface,
                                  Vector3f &position, Vector3f &direction)
{
    if (onSurface)
    {
        actor.GetRandomPointAndNormalInShape(shape.Get(), &position, &direction);
    }
    else
    {
        Vector3f point(Vector3f::Uninitialized);
        position = *actor.GetRandomPointInShape(&point, shape.Get());
    }
}
} // namespace GraphicsStructures
