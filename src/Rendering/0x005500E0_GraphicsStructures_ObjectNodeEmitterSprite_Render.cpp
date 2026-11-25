#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x005500E0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::Render(void* context)
{
    unsigned flags = owner->GetFlags();
    if (flags & 0x20) {
        SubmitSplats(context);
        float zero = 0.0f;
        if (!(opacity <= zero)) {
            unsigned n = GetParticleCount();
            if (n > 0 && unk50C == 1) {
                unk50C = 0;
                materialInstance->Render(GetDrawBatch(), context, reinterpret_cast<void*>(1));
            }
        }
    }
}
