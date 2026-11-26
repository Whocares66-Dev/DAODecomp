#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"

namespace GraphicsStructures {
__forceinline bool IsExpired(const Splat& splat)
{
    if (splat.age < 0.0f)
        return true;
    return splat.inverseLife * splat.age >= 1.0;
}
}

// FUNCTION: 0x005411B0
void GraphicsStructures::ObjectNodeEmitter::UpdateSplats(float dt)
{
    if (!splatObject)
        return;

    float delta = 0.0f;
    float lastFrame = 1.0f;
    unsigned int count = splatObject->arr.size;
    unsigned char holdLastFrame = 0;
    if (count > 0) {
        const ObjectNodeEmitterBlueprint* blueprint = emitterBlueprint;
        if (blueprint->splat.flip.flag0) {
            holdLastFrame = blueprint->splat.flip.flag8;
            unsigned int numFrames = (unsigned int)blueprint->splat.flip.flag2 * (unsigned int)blueprint->splat.flip.flag1;
            float frames = (float)numFrames;
            delta = blueprint->splat.flip.unk4 * dt / frames;
            lastFrame = frames / (float)(numFrames + 1);
        }

        unsigned int i = 0;
        while (i < count) {
            Splat* splat = &splatObject->arr[i];
            if (splat->age >= 0.0f)
                splat->age = static_cast<volatile float&>(splat->age) + dt;

            if (IsExpired(*splat)) {
                splatObject->vertexPool->ReleaseSlot(splat->poolSlot);
                RemoveAt(i, &splatObject->arr);
                --i;
                --count;
            } else {
                if (holdLastFrame && float(static_cast<volatile float&>(splat->unk30) + delta) >= 1.0f)
                    splat->unk30 = lastFrame;
                else
                    splat->unk30 = splat->unk30 + static_cast<volatile float&>(delta);
            }
            ++i;
        }
    }
}
