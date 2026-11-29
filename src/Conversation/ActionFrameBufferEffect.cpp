#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "Math/VectorUA4f.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FrameBufferEffects.h"
#include "dao_vc8_intrin.h"

#pragma intrinsic(_ReadWriteBarrier)

typedef EC::Cutscene::Actor::ActionFrameBufferEffect FrameAction;
typedef FrameAction::Key Key;
typedef FrameAction::ParameterValue ParameterValue;

template __declspec(noinline) void std::vector<Key>::_Tidy();
template __declspec(noinline) void std::vector<ParameterValue>::_Tidy();

static __forceinline Key *KeyAt(ECBase::ECDynArray<Key> &keys, unsigned i, int off)
{
    _ReadWriteBarrier();
    if (i < keys.InlineSize())
    {
        _ReadWriteBarrier();
        return (Key *)((char *)keys.RawFirst() + off);
    }
    return &FrameAction::s_emptyKey;
}
static __forceinline Key *DefaultAt(ECBase::ECDynArray<Key> &keys, unsigned i, int off)
{
    _ReadWriteBarrier();
    if (i < keys.InlineSize())
    {
        _ReadWriteBarrier();
        Key *found = (Key *)((char *)keys.RawFirst() + off);
        _ReadWriteBarrier();
        return found;
    }
    _ReadWriteBarrier();
    return &FrameAction::s_emptyKey;
}
static __forceinline Key *KeyAtUncached(ECBase::ECDynArray<Key> &keys, unsigned i, int off)
{
    if (i < keys.InlineSize())
    {
        _ReadWriteBarrier();
        return (Key *)((char *)keys.RawFirst() + off);
    }
    return &FrameAction::s_emptyKey;
}
static __forceinline ParameterValue *ParamAt(ECBase::ECDynArray<ParameterValue> &parameters, unsigned j, int off)
{
    _ReadWriteBarrier();
    if (parameters.RawFirst() == 0 || j >= (unsigned)(parameters.RawLast() - parameters.RawFirst()))
        return &FrameAction::s_emptyParameter;
    _ReadWriteBarrier();
    return (ParameterValue *)((char *)parameters.RawFirst() + off);
}
static __forceinline ParameterValue *ParamAtTarget(ECBase::ECDynArray<ParameterValue> &parameters, unsigned j, int off)
{
    _ReadWriteBarrier();
    if (j < parameters.InlineSize())
    {
        _ReadWriteBarrier();
        return (ParameterValue *)((char *)parameters.RawFirst() + off);
    }
    return &FrameAction::s_emptyParameter;
}

// From
// src/Conversation/0x007D4500_EC_Cutscene_Actor_ActionFrameBufferEffect_Update.cpp
// FUNCTION: 0x007D4500
void EC::Cutscene::Actor::ActionFrameBufferEffect::Update(float dt, float tLocal)
{
    if (effect == 0)
        return;
    if (addedToScreenList == 0)
    {
        g_screenFrameBufferEffects.Add(effect, 1);
        addedToScreenList = 1;
    }
    Actor *ac = actor;
    effect->SetEnabled(ac->master != 0 || ac->player->cameraActor == actor);

    unsigned i = 0;
    int off = 0;
    for (; i < keys.InlineSize(); i++, off += 12)
    {
        Key *valueKey = DefaultAt(keys, i, off);
        float value = valueKey->def;
        if (KeyAtUncached(keys, i, off)->curve != -1)
        {
            value = EvalCurve(KeyAt(keys, i, off)->curve, tLocal);
        }
        KeyAt(keys, i, off)->res->SetValue(value);
    }

    unsigned j = 0;
    int off2 = 0;
    for (; j < parameters.InlineSize(); j++, off2 += 24)
    {
        ParameterValue p = *ParamAt(parameters, j, off2);
        for (int k = 0; k < 4; k++)
        {
            int c = p.curve[k];
            if (c != -1)
                p.v[c] = EvalCurve(c, tLocal);
        }
        Math::VectorUA4f tmp(p.v);
        reinterpret_cast<Math::VectorUA4f *>(ParamAtTarget(parameters, j, off2)->target->vecRaw)
            ->Math::VectorUA4f::VectorUA4f((const void *)&tmp);
    }

    if (timeResource != 0)
    {
        switch (timeResource->kind)
        {
        case 3:
            ((Renderer::FBFloat32Resource *)timeResource)->SetValue(tLocal);
            break;
        case 5:
            ((Renderer::FBFloat32Resource *)timeResource)->rangeMin = tLocal;
            break;
        }
    }
    float duration = stop - start;
    if (tLocal >= duration)
    {
        Renderer::FrameBufferEffect *e = effect;
        g_screenFrameBufferEffects.effects.RemoveValue(e);
        addedToScreenList = 0;
    }
}

// From
// src/Conversation/0x007D4800_EC_Cutscene_Actor_ActionFrameBufferEffect_Reset.cpp
// FUNCTION: 0x007D4800
void EC::Cutscene::Actor::ActionFrameBufferEffect::Reset()
{
    Renderer::FrameBufferEffect *entry = effect;
    g_screenFrameBufferEffects.effects.RemoveValue(entry);
    addedToScreenList = 0;
}

// FUNCTION: 0x007D96D0
EC::Cutscene::Actor::ActionFrameBufferEffect::~ActionFrameBufferEffect()
{
    Renderer::FrameBufferEffect *e = effect;
    g_screenFrameBufferEffects.effects.RemoveValue(e);
    if (effect)
    {
        delete effect;
    }
}
