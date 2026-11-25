#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Graphics/ISceneInstance.h"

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