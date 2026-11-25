#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Graphics/ISceneInstance.h"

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