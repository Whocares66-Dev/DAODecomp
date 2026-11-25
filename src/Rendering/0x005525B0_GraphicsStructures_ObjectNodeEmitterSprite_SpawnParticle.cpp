#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Graphics/ISceneInstance.h"

namespace GraphicsStructures { extern unsigned ParticleRandomSeedSpawn; }

// FUNCTION: 0x005525B0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::SpawnParticle(void* position, void* direction, void* updateContext, bool directionGiven)
{
    if (GetParticleCount() < 0x100) {
        particles.SetSize(GetParticleCount() + 1);
        PhysicsSpriteParticle* p = &particles[GetParticleCount() - 1];
        ObjectNodeEmitterSprite<PhysicsSpriteParticle>* __restrict self = this;
        unsigned seed1 = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
        double sc = 6.103701889514923e-05;
        float t = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        float life = t * params.unk18 + params.unk14;
        if (life <= 0.0f) {
            life = params.unk14;
        }
        seed1 = seed1 * 0x343fd + 0x269ec3;
        p->inverseLife = 1.0f / life;
        p->age = 0.0f;
        PhysicsSpriteParticle* __restrict spinParticle = p;
        unsigned seed2 = (seed1 >> 16) & 0x7fff; seed1 = seed1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = seed1;
        float t2 = (float)(int)seed2 * sc - 1.0;
        spinParticle->rotationSpeed = t2 * self->params.unk30 + self->params.unk2C;
        float t3 = (float)(int)((seed1 >> 16) & 0x7fff) * sc - 1.0;
        p->scale = t3 * params.unk38 + 1.0f;

        if (emitterBlueprint->unk203 != 0) {
            unsigned seed4 = seed1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = seed4;
            p->flipbookPosition = (float)(int)((seed4 >> 16) & 0x7fff) * 3.0518509447574615e-05;
        } else { p->flipbookPosition = 0.0f; }
        Birth(p->position.m128_f32, static_cast<const float*>(position), static_cast<const float*>(direction), directionGiven);
        if (emitterBlueprint->flags130 & 1) {
            p->CreatePhysicsActor(static_cast<Physics::PhysicsScene*>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        p->InitOrientation(updateContext, &params, emitterBlueprint->unk19C, emitterBlueprint->unk1A0, &worldRotation);
    }
}