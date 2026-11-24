#include "Graphics/MaterialEffectPass.h"
#include "Renderer/FrameBufferEffects.h"

// FUNCTION: 0x00505D40
bool Graphics::MaterialEffectPass::LoadFrameBufferEffect(const ECBase::ECString& effectName)
{
    Renderer::FrameBufferEffects local(1);
    if (local.LoadAndAdd(const_cast<ECBase::ECString*>(&effectName), true) >= 1) {
        Renderer::FrameBufferEffect* found = local.Find(const_cast<ECBase::ECString*>(&effectName));
        if (found != 0) {
            Renderer::FrameBufferEffect* value = found;
            local.effects.RemoveValue(value);
            if (effect != 0) {
                delete effect;
                stages.Clear(false);
            }
            effect = found;
            found->BroadcastEvent(0);
            unsigned int count = effect->GetStageCount();
            stages.ReserveIfAboveSize(count);
            return true;
        }
    }
    return false;
}
