#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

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