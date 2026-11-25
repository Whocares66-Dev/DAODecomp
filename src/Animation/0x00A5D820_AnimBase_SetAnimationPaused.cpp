#include "AnimModelLods.h"
#include "Graphics/IAnimatable.h"

// FUNCTION: 0x00A5D820
void AnimBase::SetAnimationPaused(unsigned char paused)
{
    float f = paused ? 0.0f : 1.0f;
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        Graphics::IAnimatable* s = m->AsAnimatable();
        if (s != 0) {
            s->SetAnimationSpeed((double)f);
        }
    }
    rootMotion.pauseFactor = f;
}
