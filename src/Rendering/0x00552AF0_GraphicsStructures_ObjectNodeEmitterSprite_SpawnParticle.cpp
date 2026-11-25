#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Graphics/ISceneInstance.h"

namespace GraphicsStructures { extern unsigned ParticleRandomSeedSpawn; }

// FUNCTION: 0x00552AF0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::SpawnParticle(void* position, void* direction, void* updateContext, bool directionGiven)
{
    unsigned n = GetParticleCount();
    if (n < 0x100) {
        Array<SpriteParticle>* arr = &particles;
        unsigned n2 = GetParticleCount();
        arr->SetSize(n2 + 1);
        unsigned n3 = GetParticleCount();
        SpriteParticle* p = &(*arr)[--n3];
        ObjectNodeEmitterSprite* __restrict self = this;
        unsigned s1 = ParticleRandomSeedSpawn * 0x343fd + 0x269ec3;
        int v1 = (int)((s1 >> 16) & 0x7fff);
        double dv1 = (double)v1;
        float t = (float)(dv1 * 6.103701889514923e-05 - 1.0);
        float life = t * params.unk18 + params.unk14;
        float zero = 0.0f;
        if (life <= zero) {
            life = params.unk14;
        }
        s1 = s1 * 0x343fd + 0x269ec3;
        p->inverseLife = 1.0f / life;
        p->age = 0.0f;
        int v2 = (int)((s1 >> 16) & 0x7fff);
        s1 = s1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpawn = s1;

        SpriteParticle* __restrict spinParticle = p;
        float t2 = (float)((double)v2 * 6.103701889514923e-05 - 1.0);
        spinParticle->rotationSpeed = t2 * self->params.unk30 + self->params.unk2C;
        int v3 = (int)((s1 >> 16) & 0x7fff);
        float t3 = (float)((double)v3 * 6.103701889514923e-05 - 1.0);
        p->scale = t3 * self->params.unk38 + 1.0f;
        if (emitterBlueprint->unk203 != 0) {
            unsigned s4 = s1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpawn = s4;
            int v4 = (int)((s4 >> 16) & 0x7fff);
            p->flipbookPosition = (float)((double)v4 * 3.0518509447574615e-05);
        } else {
            p->flipbookPosition = 0.0f;
        }
        Birth(p->position.m128_f32, static_cast<const float*>(position), static_cast<const float*>(direction), directionGiven);
        if (emitterBlueprint->flags130 & 1) {
            static_cast<PhysicsSpriteParticle*>(p)->CreatePhysicsActor(
                static_cast<Physics::PhysicsScene*>(owner->GetScene()->GetPhysicsScene(0)), this);
        }
        p->InitOrientation(updateContext, &params, emitterBlueprint->unk19C, emitterBlueprint->unk1A0, &worldRotation);
    }
}