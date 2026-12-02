#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"

#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SpriteParticle.h"
#include "Physics/IPhysicsScene.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

namespace GraphicsStructures
{

// FUNCTION: 0x005846E0
template <> ObjectNodeEmitterSpriteLinked<SpriteParticle>::~ObjectNodeEmitterSpriteLinked()
{
    ReleaseDrawBatch();
}

// FUNCTION: 0x00584760
template <> unsigned int ObjectNodeEmitterSpriteLinked<SpriteParticle>::GetParticleCount()
{
    unsigned int tail = unk524;
    unsigned int head = unk520;
    unsigned int count = 0;
    if (tail > head)
    {
        count = tail - head;
    }
    if (tail < head)
    {
        count = tail - head + 0x100;
    }
    return count;
}

// FUNCTION: 0x00584790
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::Render(void *context)
{
    float zero = 0.0f;
    if (opacity > zero)
    {
        unsigned int count = GetParticleCount();
        if (count > 0 && unk50C == 1)
        {
            materialInstance->Render(GetDrawBatch(), context, reinterpret_cast<void *>(1));
        }
    }
}

// FUNCTION: 0x00584860
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::GetMemoryFootprint(int *a, int *b)
{
    int *otherBytes = b;
    int *ownBytes = a;
    *ownBytes = 0;
    *otherBytes = 0;
    *ownBytes += sizeof(*this);
    int own, other;
    ObjectNodeEmitterSprite<SpriteParticle>::GetMemoryFootprint(&own, &other);
    *ownBytes += own;
    *otherBytes += other;
}

// FUNCTION: 0x005848A0
template <> ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::~ObjectNodeEmitterSpriteLinked()
{
    ReleaseDrawBatch();
}

// FUNCTION: 0x00584920
template <class T> __declspec(noinline) unsigned int ObjectNodeEmitterSpriteLinked<T>::NextRingIndex(unsigned int index)
{
    return (index + 1) & 0xff;
}

// FUNCTION: 0x005849F0
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UnregisterPhysics(void *physicsWorld)
{
    if (emitterBlueprint->flags130 & 1)
    {
        static_cast<Physics::IPhysicsScene *>(physicsWorld)->ReleaseMaterial(&owner->textureVariant);
        unsigned int index = unk520;
        unsigned int end = unk524;
        while (index != end)
        {
            index = NextRingIndex(index);
        }
    }
}

// FUNCTION: 0x00584A50
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::Clear()
{
    unsigned int index = unk520;
    if (index != unk524)
    {
        unsigned int end = static_cast<volatile unsigned int &>(unk524);
        do
        {
            index = NextRingIndex(index);
        } while (index != end);
    }
    unk520 = 0;
    unk524 = 0;
}

// FUNCTION: 0x00584A90
template <>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::SpawnParticle(void *position, void *direction, void *updateContext,
                                                                  bool directionGiven)
{
    unsigned int cur = unk524;
    unsigned int ring = NextRingIndex(cur);
    unsigned int cnt = emitterBlueprint->unk2B0;
    if (cnt > 0)
    {
        unk528 = (unk528 + 1) % cnt;
    }
    if (ring != unk520)
    {
        SpriteParticle *p = &particles[cur];
        unsigned int seed = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        int a = (seed >> 16) & 0x7fff;
        p->inverseLife = 1.0f / params.life;
        p->age = 0.0f;
        seed = seed * 0x343fd + 0x269ec3;
        ParticleRandomSeedRibbon = seed;
        p->rotationSpeed =
            (float)(a * 6.103701889514923e-05 - 1.0) * params.initialRotationSpeedRange + params.initialRotationSpeed;
        p->scale =
            (float)((float)(int)((seed >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0) * params.scaleRange + 1.0f;
        Birth(p->position.m128_f32, static_cast<const float *>(position), static_cast<const float *>(direction), false);
        float local_10[4];
        local_10[0] = 0.0f;
        local_10[1] = 0.0f;
        local_10[2] = 0.0f;
        local_10[3] = 1.0f;
        worldMatrix.ToQuaternion(local_10, owner->GetScale());
        if (emitterBlueprint->flags130 & 1)
        {
            static_cast<PhysicsSpriteParticle *>(p)->CreatePhysicsActor(
                static_cast<Physics::PhysicsScene *>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        unk524 = ring;
    }
}

// FUNCTION: 0x00584C00
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    unk520 = NextRingIndex(unk520);
}

// FUNCTION: 0x00584C20
template <> void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UpdateParticles(void *context, float dt)
{
    unsigned int idx = unk520;
    if (idx != unk524)
    {
        do
        {
            SpriteParticle *p = &particles[idx];
            float zero = 0.0f;
            if (p->age >= zero)
            {
                p->age = dt + p->age;
            }
            bool dead = p->age < zero;
            if (!dead)
            {
                dead = 1.0f <= p->inverseLife * p->age;
            }
            if (dead)
            {
                unsigned int index = unk520;
                RemoveOldestParticle(index);
                while (index != idx)
                {
                    index = NextRingIndex(index);
                    RemoveOldestParticle(index);
                }
            }
            else
            {
                p->Update(context, &params, dt);
            }
            idx = NextRingIndex(idx);
        } while (idx != unk524);
    }
    unsigned int i = unk520;
    if (i != unk524)
    {
        do
        {
            particles[i].UpdateOrientation(context, &params, dt);
            i = NextRingIndex(i);
        } while (i != unk524);
    }
}

// FUNCTION: 0x00584D40
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::UnregisterPhysics(void *physicsWorld)
{
    if (emitterBlueprint->flags130 & 1)
    {
        static_cast<Physics::IPhysicsScene *>(physicsWorld)->ReleaseMaterial(&owner->textureVariant);
        unsigned int index = unk520;
        if (index != unk524)
        {
            do
            {
                particles[index].ReleasePhysicsActor();
                index = NextRingIndex(index);
            } while (index != unk524);
        }
    }
}

// FUNCTION: 0x00584DB0
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::Clear()
{
    unsigned int index = unk520;
    if (index != unk524)
    {
        do
        {
            particles[index].ReleasePhysicsActor();
            index = NextRingIndex(index);
        } while (index != unk524);
    }
    unk520 = 0;
    unk524 = 0;
}

// FUNCTION: 0x00584E10
template <>
void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::SpawnParticle(void *position, void *direction,
                                                                         void *updateContext, bool directionGiven)
{
    unsigned int idx = unk524;
    unsigned int next = NextRingIndex(idx);
    unsigned int count = emitterBlueprint->unk2B0;
    if (count > 0)
    {
        unk528 = (unk528 + 1) % count;
    }
    if (next != unk520)
    {
        PhysicsSpriteParticle *__restrict p = &particles[idx];
        ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle> *__restrict self = this;
        unsigned int s1 = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        int r1 = (int)((s1 >> 16) & 0x7fff);
        p->inverseLife = 1.0f / params.life;
        p->age = 0.0f;
        p->rotationSpeed = (float)((float)r1 * 6.103701889514923e-05 - 1.0) * self->params.initialRotationSpeedRange +
                           self->params.initialRotationSpeed;
        ParticleRandomSeedRibbon = s1 * 0x343fd + 0x269ec3;
        p->scale = (float)((float)(int)((ParticleRandomSeedRibbon >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0) *
                       self->params.scaleRange +
                   1.0;
        Birth(p->position.m128_f32, static_cast<const float *>(position), static_cast<const float *>(direction), false);
        Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
        worldMatrix.ToQuaternion(&q.x, (float)owner->GetScale());
        if ((emitterBlueprint->flags130 & 1) != 0)
        {
            p->CreatePhysicsActor(static_cast<Physics::PhysicsScene *>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        unk524 = next;
    }
}

// FUNCTION: 0x00584F80
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    particles[index].ReleasePhysicsActor();
    unk520 = NextRingIndex(unk520);
}

// FUNCTION: 0x00584FC0
template <> void ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::UpdateParticles(void *context, float dt)
{
    unsigned int idx = unk520;
    if (idx != unk524)
    {
        do
        {
            PhysicsSpriteParticle *p = &particles[idx];
            float zero = 0.0f;
            if (p->age >= zero)
            {
                p->age = dt + p->age;
            }
            bool dead = p->age < zero;
            if (!dead)
            {
                dead = 1.0f <= p->inverseLife * p->age;
            }
            if (dead)
            {
                unsigned int index = unk520;
                RemoveOldestParticle(index);
                while (index != idx)
                {
                    index = NextRingIndex(index);
                    RemoveOldestParticle(index);
                }
            }
            else
            {
                p->UpdateFromPhysics(context, &params, dt);
            }
            idx = NextRingIndex(idx);
        } while (idx != unk524);
    }
    unsigned int i = unk520;
    if (i != unk524)
    {
        do
        {
            particles[i].UpdateOrientation(context, &params, dt);
            i = NextRingIndex(i);
        } while (i != unk524);
    }
}

// FUNCTION: 0x00585830
template <>
ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>::ObjectNodeEmitterSpriteLinked(Object *owner,
                                                                                    ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitterSprite<PhysicsSpriteParticle>(owner, blueprint)
{
    unk52C = 0.0f;
    unk520 = 0;
    unk524 = 0;
    unk528 = 0xffffffff;
    ObjectNodeEmitterBlueprint *obj = static_cast<ObjectNodeEmitterBlueprint *>(blueprint->GetEmitterBlueprint());
    if (obj != 0)
    {
        float v;
        if (obj->flip.flag3 != 0)
        {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            v = (float)(int)((ParticleRandomSeedRibbon >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
        }
        else
        {
            v = 0.0f;
        }
        unk52C = v;
    }
    particles.SetSize(0x101);
}

// FUNCTION: 0x00586090
template <>
ObjectNodeEmitterSpriteLinked<SpriteParticle>::ObjectNodeEmitterSpriteLinked(Object *owner,
                                                                             ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitterSprite<SpriteParticle>(owner, blueprint)
{
    unk52C = 0.0f;
    unk520 = 0;
    unk524 = 0;
    unk528 = 0xffffffff;
    ObjectNodeEmitterBlueprint *obj = static_cast<ObjectNodeEmitterBlueprint *>(blueprint->GetEmitterBlueprint());
    if (obj != 0)
    {
        float v;
        if (obj->flip.flag3 != 0)
        {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            v = (float)(int)((ParticleRandomSeedRibbon >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
        }
        else
        {
            v = 0.0f;
        }
        unk52C = v;
    }
    particles.SetSize(0x101);
}

} // namespace GraphicsStructures

unsigned int GraphicsStructures::ParticleRandomSeedRibbon;
