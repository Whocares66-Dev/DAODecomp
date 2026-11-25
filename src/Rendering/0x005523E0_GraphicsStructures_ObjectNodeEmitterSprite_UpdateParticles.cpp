#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

// FUNCTION: 0x005523E0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::UpdateParticles(void* updateContext, float dt)
{
    UpdateSplats(dt);
    float rate = 0.0f;
    ObjectNodeEmitterBlueprint* ep = emitterBlueprint;
    if (ep->unk200 != 0) {
        unsigned int frameCount = ep->unk202 * ep->unk201;
        rate = (ep->unk204 * dt) / (float)frameCount;
    }
    unsigned int count = GetParticleCount();
    unsigned int index = 0;
    if (count > 0) {
        do {
            PhysicsSpriteParticle* p = &particles[index];
            float zero = 0.0f;
            if (p->age >= zero) {
                p->age += dt;
            }
            bool updateOrientation = false;
            if (p->touchedWorld == 1) {
                SpawnSplat(p);
            removeParticle:
                RemoveParticleSwapLast(index, &particles);
                --index;
                --count;
            } else {
                if (p->age < zero || 1.0 <= p->inverseLife * p->age)
                    goto removeParticle;
                p->UpdateFromPhysics(updateContext, &params, dt);
                updateOrientation = true;
            }
            if (updateOrientation) {
                p->UpdateOrientation(updateContext, &params, dt);
                p->flipbookPosition += static_cast<const volatile float&>(rate);
            }
            ++index;
        } while (index < count);
    }
}