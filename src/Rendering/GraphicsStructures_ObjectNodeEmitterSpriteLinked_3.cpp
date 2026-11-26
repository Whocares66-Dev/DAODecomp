#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"

// From src/Rendering/0x00584A90_GraphicsStructures_ObjectNodeEmitterSpriteLinked_SpawnParticle.cpp
// FUNCTION: 0x00584A90
template<>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::SpawnParticle(void* position, void* direction, void* updateContext, bool directionGiven)
{
    unsigned int cur = unk524;
    unsigned int ring = NextRingIndex(cur);
    unsigned int cnt = emitterBlueprint->unk2B0;
    if (cnt > 0) {
        unk528 = (unk528 + 1) % cnt;
    }
    if (ring != unk520) {
        SpriteParticle* p = &particles[cur];
        unsigned int seed = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        int a = (seed >> 16) & 0x7fff;
        p->inverseLife = 1.0f / params.unk14;
        p->age = 0.0f;
        seed = seed * 0x343fd + 0x269ec3;
        ParticleRandomSeedRibbon = seed;
        p->rotationSpeed = (float)(a * 6.103701889514923e-05 - 1.0) * params.unk30 + params.unk2C;
        p->scale = (float)((float)(int)((seed >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0) * params.unk38 + 1.0f;
        Birth(p->position.m128_f32, static_cast<const float*>(position), static_cast<const float*>(direction), false);
        float local_10[4];
        local_10[0] = 0.0f;
        local_10[1] = 0.0f;
        local_10[2] = 0.0f;
        local_10[3] = 1.0f;
        worldMatrix.ToQuaternion(local_10, owner->GetScale());
        if (emitterBlueprint->flags130 & 1) {
            static_cast<PhysicsSpriteParticle*>(p)->CreatePhysicsActor(static_cast<Physics::PhysicsScene*>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        unk524 = ring;
    }
}

// From src/Rendering/0x00584D40_GraphicsStructures_ObjectNodeEmitterSpriteLinked_UnregisterPhysics.cpp
// FUNCTION: 0x00584D40
template<>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::UnregisterPhysics(void* physicsWorld)
{
    if (emitterBlueprint->flags130 & 1) {
        static_cast<Physics::IPhysicsScene*>(physicsWorld)->ReleaseMaterial(&owner->textureVariant);
        unsigned int index = unk520;
        if (index != unk524) {
            do {
                particles[index].ReleasePhysicsActor();
                index = NextRingIndex(index);
            } while (index != unk524);
        }
    }
}

// From src/Rendering/0x00584DB0_GraphicsStructures_ObjectNodeEmitterSpriteLinked_Clear.cpp
// FUNCTION: 0x00584DB0
template<>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::Clear()
{
    unsigned int index = unk520;
    if (index != unk524) {
        do {
            particles[index].ReleasePhysicsActor();
            index = NextRingIndex(index);
        } while (index != unk524);
    }
    unk520 = 0;
    unk524 = 0;
}

// From src/Rendering/0x00584E10_GraphicsStructures_ObjectNodeEmitterSpriteLinked_SpawnParticle.cpp
// FUNCTION: 0x00584E10
template<>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::SpawnParticle(void* position, void* direction, void* updateContext, bool directionGiven)
{
    unsigned int idx = unk524;
    unsigned int next = NextRingIndex(idx);
    unsigned int count = emitterBlueprint->unk2B0;
    if (count > 0) {
        unk528 = (unk528 + 1) % count;
    }
    if (next != unk520) {
        PhysicsSpriteParticle* __restrict p = &particles[idx];
        ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>* __restrict self = this;
        unsigned int s1 = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
        int r1 = (int)((s1 >> 16) & 0x7fff);
        p->inverseLife = 1.0f / params.unk14;
        p->age = 0.0f;
        p->rotationSpeed = (float)((float)r1 * 6.103701889514923e-05 - 1.0) * self->params.unk30 + self->params.unk2C;
        ParticleRandomSeedRibbon = s1 * 0x343fd + 0x269ec3;
        p->scale = (float)((float)(int)((ParticleRandomSeedRibbon >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0) * self->params.unk38 + 1.0;
        Birth(p->position.m128_f32, static_cast<const float*>(position), static_cast<const float*>(direction), false);
        Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
        worldMatrix.ToQuaternion(&q.x, (float)owner->GetScale());
        if ((emitterBlueprint->flags130 & 1) != 0) {
            p->CreatePhysicsActor(static_cast<Physics::PhysicsScene*>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        unk524 = next;
    }
}

// From src/Rendering/0x00584F80_GraphicsStructures_ObjectNodeEmitterSpriteLinked_RemoveOldestParticle.cpp
// FUNCTION: 0x00584F80
template<>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    particles[index].ReleasePhysicsActor();
    unk520 = NextRingIndex(unk520);
}

// From src/Rendering/0x00584FC0_GraphicsStructures_ObjectNodeEmitterSpriteLinked_UpdateParticles.cpp
// FUNCTION: 0x00584FC0
template<>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::UpdateParticles(void* context, float dt)
{
    unsigned int idx = unk520;
    if (idx != unk524) {
        do {
            PhysicsSpriteParticle* p = &particles[idx];
            float zero = 0.0f;
            if (p->age >= zero) {
                p->age = dt + p->age;
            }
            bool dead = p->age < zero;
            if (!dead) {
                dead = 1.0f <= p->inverseLife * p->age;
            }
            if (dead) {
                unsigned int index = unk520;
                RemoveOldestParticle(index);
                while (index != idx) {
                    index = NextRingIndex(index);
                    RemoveOldestParticle(index);
                }
            } else {
                p->UpdateFromPhysics(context, &params, dt);
            }
            idx = NextRingIndex(idx);
        } while (idx != unk524);
    }
    unsigned int i = unk520;
    if (i != unk524) {
        do {
            particles[i].UpdateOrientation(context, &params, dt);
            i = NextRingIndex(i);
        } while (i != unk524);
    }
}

// From src/Rendering/0x00585830_GraphicsStructures_ObjectNodeEmitterSpriteLinked_ObjectNodeEmitterSpriteLinked.cpp
// FUNCTION: 0x00585830
template<>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::ObjectNodeEmitterSpriteLinked(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>(owner, blueprint)
{
    unk52C = 0.0f;
    unk520 = 0;
    unk524 = 0;
    unk528 = 0xffffffff;
    ObjectNodeEmitterBlueprint* obj = static_cast<ObjectNodeEmitterBlueprint*>(blueprint->vf80());
    if (obj != 0) {
        float v;
        if (obj->unk203 != 0) {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            v = (float)(int)((ParticleRandomSeedRibbon >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
        } else {
            v = 0.0f;
        }
        unk52C = v;
    }
    particles.SetSize(0x101);
}

// From src/Rendering/0x00586090_GraphicsStructures_ObjectNodeEmitterSpriteLinked_ObjectNodeEmitterSpriteLinked.cpp
// FUNCTION: 0x00586090
template<>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::ObjectNodeEmitterSpriteLinked(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>(owner, blueprint)
{
    unk52C = 0.0f;
    unk520 = 0;
    unk524 = 0;
    unk528 = 0xffffffff;
    ObjectNodeEmitterBlueprint* obj = static_cast<ObjectNodeEmitterBlueprint*>(blueprint->vf80());
    if (obj != 0) {
        float v;
        if (obj->unk203 != 0) {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            v = (float)(int)((ParticleRandomSeedRibbon >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
        } else {
            v = 0.0f;
        }
        unk52C = v;
    }
    particles.SetSize(0x101);
}
