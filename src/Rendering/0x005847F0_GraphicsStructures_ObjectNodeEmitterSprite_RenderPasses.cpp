#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x005847F0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::RenderPasses(void* a, void* b, void* c)
{
    float zero = 0.0f;
    if (!(opacity <= zero)) {
        if ((owner->GetFlags() & 0x20) != 0) {
            if (GetParticleCount() > 0) {
                materialInstance->RenderPasses(GetDrawBatch(), a, reinterpret_cast<void*>(1), static_cast<Graphics::MaterialParameterBlock*>(b), reinterpret_cast<unsigned>(c));
            }
        }
    }
}
