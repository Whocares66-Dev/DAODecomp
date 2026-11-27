#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"

#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SpriteParticle.h"
#include "Physics/IPhysicsScene.h"

namespace GraphicsStructures {

// FUNCTION: 0x00584760
template<>
unsigned int ObjectNodeEmitterSpriteLinked<SpriteParticle>::GetParticleCount()
{
    unsigned int tail = unk524;
    unsigned int head = unk520;
    unsigned int count = 0;
    if (tail > head) {
        count = tail - head;
    }
    if (tail < head) {
        count = tail - head + 0x100;
    }
    return count;
}

// FUNCTION: 0x00584790
template<>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::Render(void* context)
{
    float zero = 0.0f;
    if (opacity > zero) {
        unsigned int count = GetParticleCount();
        if (count > 0 && unk50C == 1) {
            materialInstance->Render(GetDrawBatch(), context, reinterpret_cast<void*>(1));
        }
    }
}

// FUNCTION: 0x00584860
template<>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::GetMemoryFootprint(int* a, int* b)
{
    int* otherBytes = b;
    int* ownBytes = a;
    *ownBytes = 0;
    *otherBytes = 0;
    *ownBytes += sizeof(*this);
    int own, other;
    ObjectNodeEmitterSprite<SpriteParticle>::GetMemoryFootprint(&own, &other);
    *ownBytes += own;
    *otherBytes += other;
}

// FUNCTION: 0x005849F0
template<>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UnregisterPhysics(void* physicsWorld)
{
    if (emitterBlueprint->flags130 & 1) {
        static_cast<Physics::IPhysicsScene*>(physicsWorld)->ReleaseMaterial(&owner->textureVariant);
        unsigned int index = unk520;
        unsigned int end = unk524;
        while (index != end) {
            index = NextRingIndex(index);
        }
    }
}

// FUNCTION: 0x00584A50
template<>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::Clear()
{
    unsigned int index = unk520;
    if (index != unk524) {
        unsigned int end = static_cast<volatile unsigned int&>(unk524);
        do {
            index = NextRingIndex(index);
        } while (index != end);
    }
    unk520 = 0;
    unk524 = 0;
}

// FUNCTION: 0x00584C00
template<>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    unk520 = NextRingIndex(unk520);
}

// FUNCTION: 0x00584C20
template<>
void ObjectNodeEmitterSpriteLinked<SpriteParticle>::UpdateParticles(void* context, float dt)
{
    unsigned int idx = unk520;
    if (idx != unk524) {
        do {
            SpriteParticle* p = &particles[idx];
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
                p->Update(context, &params, dt);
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

}
