#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "Gff4/ImageView.h"
#include "Math/VectorUA4f.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferEffects.h"
#include "WStringMap.h"
#include "dao_vc8_intrin.h"

#undef FindResource
#pragma intrinsic(_ReadBarrier)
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

static __forceinline const wchar_t *ReadName(Gff4::StructReader &reader, unsigned id)
{
    const wchar_t *fallback = 0;
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return static_cast<const wchar_t *>(reader.ReadStringPtr(field, &fallback));
}

static __forceinline Gff4::ListReader ReadParameters(Gff4::StructReader &reader)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(0x1592);
    if (field)
    {
        int fieldOffset = field->unk08;
        unsigned offset = *reinterpret_cast<unsigned *>(fieldOffset + reader.dataPtr);
        if (offset != ~0u)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            unsigned image = reinterpret_cast<unsigned>(reader.image);
            unsigned base = reader.image->dataBase + image;
            return Gff4::ListReader(base + offset, image, reader.imageSize, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

// FUNCTION: 0x007DBB60
EC::Cutscene::Actor::ActionFrameBufferEffect::ActionFrameBufferEffect(Gff4::StructReader *reader, Actor *owner)
    : Action(reader, owner), effect(0), addedToScreenList(0), keys(0), parameters(0)
{
    ECBase::ECString name(ReadName(*reader, 0x1591));
    ECBase::ECDynArray<Renderer::FrameBufferEffect *> loaded(0);
    Renderer::LoadFrameBufferEffects(name, &loaded);
    for (unsigned i = 0; i < loaded.size(); ++i)
    {
        Renderer::FrameBufferEffect *const *slot = loaded.RawFirst() + i;
        _ReadBarrier();
        Renderer::FrameBufferEffect *current = *slot;
        if (name == current->name)
        {
            effect = *(i < loaded.InlineSize() ? loaded.RawFirst() + i
                                               : &ECBase::ECDynArray<Renderer::FrameBufferEffect *>::s_default);
            loaded.RemoveAt(i);
            break;
        }
    }
    loaded.DeleteAll(false);
    if (effect)
    {
        ParameterSet params((ParameterValue()));
        Gff4::ListReader list = ReadParameters(*reader);
        for (unsigned i = 0; i < (list.first ? *list.first : 0); ++i)
        {
            struct
            {
                Gff4::TemplateView channel, scalarCurve, value, vectorCurve, name;
            } views;
            Gff4::StructReader item = list.GetStructElement(i);
            union {
                const wchar_t *name;
                float value;
            } input;
            input.name = 0;
            Gff4::Field *field = item.GetTemplateView(&views.name)->FindFieldById(0x1593);
            ECBase::ECString resourceName(static_cast<const wchar_t *>(item.ReadStringPtr(field, &input.name)));
            input.value = 0.0f;
            field = item.GetTemplateView(&views.value)->FindFieldById(0x1594);
            input.value = item.ReadFloat(field, &input.value);
            Renderer::FrameBufferResource *resource = effect->FindResource(&resourceName);
            if (!resource)
                continue;
            unsigned char zero;
            switch (resource->kind)
            {
            case 4: {
                zero = 0;
                field = item.GetTemplateView(&views.channel)->FindFieldById(0x1596);
                unsigned char channel = item.ReadByte(field, &zero);
                if (channel <= 3)
                {
                    ParameterValue *__restrict p = &params.parameters[resourceName];
                    p->target = dynamic_cast<Renderer::FBVector4fResource *>(resource);
                    p->v[static_cast<signed char>(channel)] = input.value;
                    zero = 0;
                    field = item.GetTemplateView(&views.vectorCurve)->FindFieldById(0x1595);
                    p->curve[static_cast<signed char>(channel)] = item.ReadByte(field, &zero);
                }
                break;
            }
            case 3: {
                Key p;
                p.res = dynamic_cast<Renderer::FBFloat32Resource *>(resource);
                p.def = input.value;
                zero = 0;
                field = item.GetTemplateView(&views.scalarCurve)->FindFieldById(0x1595);
                p.curve = item.ReadByte(field, &zero);
                keys.push_back(p);
                break;
            }
            }
        }
        WStringMap<ParameterValue>::Iterator it;
        if (params.parameters.size() != 0)
        {
            it.it = params.parameters.begin();
            it.valid = true;
            do
            {
                parameters.push_back(it.valid ? it.it->second : params.value);
                if (it.valid)
                {
                    ++it.it;
                    if (it.it == params.parameters.end())
                        it.valid = false;
                }
            } while (it.valid);
        }
        {
            ECBase::ECString timeName(L"Time");
            timeResource = effect->FindResource(&timeName);
        }
        if (timeResource && timeResource->kind == 5)
            static_cast<Renderer::FBEclipseResource *>(timeResource)->held = true;
        effect->SetEnabled(true);
    }
    else
    {
        effect = 0;
    }
}

EC::Cutscene::Actor::ActionFrameBufferEffect::Key EC::Cutscene::Actor::ActionFrameBufferEffect::s_emptyKey;
EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue
    EC::Cutscene::Actor::ActionFrameBufferEffect::s_emptyParameter;

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
