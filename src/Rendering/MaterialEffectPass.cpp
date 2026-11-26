#include "Graphics/MaterialEffectPass.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FrameBufferStage.h"

void __cdecl _invalid_parameter_noinfo();

typedef ECBase::ECDynArray<Renderer::FrameBufferStage*> StageArray;

// The vector's size and checked start as the exe's inline code computes them.
__forceinline unsigned StageCount(StageArray& v)
{
    return v.RawFirst() == 0 ? 0 : v.RawLast() - v.RawFirst();
}
__forceinline Renderer::FrameBufferStage** StageData(StageArray& v, unsigned i)
{
    Renderer::FrameBufferStage** begin = v.RawFirst();
    if (begin != 0 && i < StageCount(v)) {
        if (begin > v.RawLast())
            _invalid_parameter_noinfo();
        if (begin >= v.RawLast())
            _invalid_parameter_noinfo();
        return begin;
    }
    return 0;
}

// From src/Rendering/0x00505D40_Graphics_MaterialEffectPass_LoadFrameBufferEffect.cpp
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

// From src/Rendering/0x00504AE0_Graphics_MaterialEffectPass_Apply.cpp
// FUNCTION: 0x00504AE0
bool Graphics::MaterialEffectPass::Apply(int, int, int, void*, int)
{
    unsigned count = StageCount(stages);
    Renderer::FrameBufferStage** base = StageData(stages, 0);
    for (unsigned i = 0; i < count; ++i)
        base[i]->RunOwnEvent();
    return true;
}
