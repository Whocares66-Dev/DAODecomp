#include "Graphics/MaterialEffectPass.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FrameBufferStage.h"

template <> ECBase::ECDynArray<Renderer::FrameBufferStage *>::ECDynArray(unsigned int);
template <> void ECBase::ECDynArray<Renderer::FrameBufferStage *>::Clear(bool);
template <> void std::vector<Renderer::FrameBufferStage *>::push_back(Renderer::FrameBufferStage *const &);
template <> __declspec(nothrow) void std::vector<Renderer::FrameBufferStage *>::_Tidy();
template <> inline ECBase::ECDynArray<Renderer::FrameBufferStage *>::~ECDynArray()
{
}

typedef ECBase::ECDynArray<Renderer::FrameBufferStage *> StageArray;

// The vector's size and checked start as the exe's inline code computes them.
static __forceinline unsigned StageCount(StageArray &v)
{
    return v.RawFirst() == 0 ? 0 : v.RawLast() - v.RawFirst();
}
static __forceinline Renderer::FrameBufferStage **StageData(StageArray &v, unsigned i)
{
    Renderer::FrameBufferStage **begin = v.RawFirst();
    if (begin != 0 && i < StageCount(v))
    {
        if (begin > v.RawLast())
            _invalid_parameter_noinfo();
        if (begin >= v.RawLast())
            _invalid_parameter_noinfo();
        return begin;
    }
    return 0;
}

// FUNCTION: 0x00503970
bool Graphics::MaterialEffectPass::Validate()
{
    return valid;
}

// FUNCTION: 0x00504AE0
bool Graphics::MaterialEffectPass::Apply(void *, void *, void *, MaterialParameterBlock *, unsigned int)
{
    unsigned count = StageCount(stages);
    Renderer::FrameBufferStage **base = StageData(stages, 0);
    for (unsigned i = 0; i < count; ++i)
        base[i]->RunOwnEvent();
    return true;
}

// FUNCTION: 0x00504E30
Graphics::MaterialEffectPass::~MaterialEffectPass()
{
    if (effect != 0)
    {
        delete effect;
        effect = 0;
    }
}

// FUNCTION: 0x00504EB0
bool Graphics::MaterialEffectPass::AddStage(const ECBase::ECString &name)
{
    if (effect != 0)
    {
        Renderer::FrameBufferStage *stage = effect->FindStage(name);
        if (stage != 0)
        {
            stages.push_back(stage);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00505D40
bool Graphics::MaterialEffectPass::LoadFrameBufferEffect(const ECBase::ECString &effectName)
{
    Renderer::FrameBufferEffects local(1);
    if (local.LoadAndAdd(const_cast<ECBase::ECString *>(&effectName), true) >= 1)
    {
        Renderer::FrameBufferEffect *found = local.Find(const_cast<ECBase::ECString *>(&effectName));
        if (found != 0)
        {
            Renderer::FrameBufferEffect *value = found;
            local.effects.RemoveValue(value);
            if (effect != 0)
            {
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

// FUNCTION: 0x00505E50
bool Graphics::MaterialEffectPass::AddAllStages()
{
    if (effect != 0)
    {
        stages.Clear(false);
        unsigned int count = effect->GetStageCount();
        unsigned int index = 0;
        if (count > 0)
        {
            do
            {
                Renderer::FrameBufferStage *stage = effect->GetStage(index);
                stages.push_back(stage);
                ++index;
            } while (index < count);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x00505EC0
bool Graphics::MaterialEffectPass::Load()
{
    return valid = AddAllStages();
}

// FUNCTION: 0x005064B0
Graphics::MaterialEffectPass::MaterialEffectPass() : effect(0)
{
    valid = false;
}
