// Keeping LoadModel in CCVisualEffect.cpp preserves its stack argument convention here.
#include "CCVisualEffect.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "ECBase/ECStaticArray.h"
#include "Graphics/IBaseObject.h"
#include "SoundEventInstance.h"
#include "Stub.h"
#include "VisualEffectCache.h"
#include "VisualEffectParams.h"

extern VisualEffectCache g_visualEffectCache;
extern ECBase::ECString g_emptyWString;
extern wchar_t DAT_00ADEE0C[];

namespace
{
typedef VisualEffectCache::VisualEffectEntry VisualEffectCacheEntry;

__forceinline ECBase::ECString &ArrayElement(WStringArray &array, unsigned index)
{
    if (index >= array.count)
    {
        return g_emptyWString;
    }
    return array.items[index];
}

__forceinline float &ArrayElement(FixedArray<float> &array, unsigned index)
{
    if (index >= array.count)
    {
        return ECBase::ECStaticArray<float>::s_default;
    }
    return static_cast<float *>(array.data)[index];
}

__forceinline const wchar_t *StringChars(const ECBase::ECString &text)
{
    return text.c_str();
}

__forceinline Graphics::IBaseObject *CurrentModel(AnimBase *anim)
{
    return anim->modelLods->currentModel;
}

} // namespace

// FUNCTION: 0x007EA550
bool CCVisualEffect::LoadFromRow(const VisualEffectParams &params, Graphics::IBaseObject *crustTarget, float size)
{
    const VisualEffectParams *desc = &params;
    row = desc->f0;
    Math::VectorUA4f *suppliedTint = desc->tint;
    Math::VectorUA4f *tint = 0;
    if (!suppliedTint)
    {
        VisualEffectCacheEntry *entry = static_cast<VisualEffectCacheEntry *>(g_visualEffectCache.GetEntry(row));
        ECBase::ECString &colorString = entry->tint;
        unsigned color = colorString.WideToLong();
        if (color)
        {
            float a = (float)(color >> 24) / 255.0;
            float r = (float)((color >> 16) & 255) / 255.0;
            float g = (float)((color >> 8) & 255) / 255.0;
            float b = (float)(color & 255) / 255.0;
            tint = new Math::VectorUA4f(r, g, b, a);
        }
    }
    WStringArray *names = &static_cast<VisualEffectCacheEntry *>(g_visualEffectCache.GetEntry(row))->modelNames;
    unsigned sizeKey = row;
    FixedArray<float> *sizes = &static_cast<VisualEffectCacheEntry *>(g_visualEffectCache.GetEntry(sizeKey))->sizes;
    ECBase::ECString name(ArrayElement(*names, 0));
    float baseSize = ArrayElement(*sizes, 0);
    if (size > 0.0f && baseSize > 0.0f)
    {
        unsigned count = 0;
        for (unsigned j = 0; j < names->count && !ArrayElement(*names, j).empty(); ++j)
            ++count;
        for (unsigned i = 1; i < count; ++i)
        {
            if (!(size > ArrayElement(*sizes, i - 1)))
                break;
            if (size <= ArrayElement(*sizes, i))
            {
                float &lower = ArrayElement(*sizes, i - 1);
                float &upper = ArrayElement(*sizes, i);
                double lowerDistance = size - lower;
                float upperDistance = upper - size;
                if (upperDistance >= lowerDistance)
                {
                    name = ArrayElement(*names, i - 1);
                    baseSize = ArrayElement(*sizes, i - 1);
                }
                else
                {
                    name = ArrayElement(*names, i);
                    baseSize = ArrayElement(*sizes, i);
                }
                break;
            }
            if (i + 1 >= count)
            {
                name = ArrayElement(*names, i);
                baseSize = ArrayElement(*sizes, i);
            }
        }
    }
    name = name.Trim(DAT_00ADEE0C);
    unsigned crustKey = row;
    VisualEffectCacheEntry *crustEntry = static_cast<VisualEffectCacheEntry *>(g_visualEffectCache.GetEntry(crustKey));
    bool crust = crustEntry->crustEffect;
    if (crust == true && !crustTarget)
        return false;
    if (!LoadModel(name, crustTarget, crust))
        return false;
    if (Stub::ReturnFalse())
        vf70(StringChars(name));
    unsigned flagKey = row;
    VisualEffectCacheEntry *flagEntry = static_cast<VisualEffectCacheEntry *>(g_visualEffectCache.GetEntry(flagKey));
    if (flagEntry->pauseAnimate)
    {
        Graphics::IBaseObject *obj = CurrentModel(animBase);
        if (obj)
            obj->SetFlagBits(0x2000);
    }
    if (durationSound)
    {
        delete durationSound;
        durationSound = 0;
    }
    float ratio = 1.0f;
    if (size > 0.0f && baseSize > 0.0f)
        ratio = size / baseSize;
    SetScale(desc->scale * ratio);
    if (desc->tint)
        SetTint(desc->tint);
    else if (tint)
        SetTint(tint);
    if (tint)
        delete tint;
    ECBase::ECString label;
    ECBase::ECString::Format(&label, L"(%u)%ls", CGameObject_data.Get(), StringChars(name));
    vf70(StringChars(label));
    vf64();
    return true;
}

// FUNCTION: 0x007E9C40
void CCVisualEffect::SetScale(float scale)
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject *model = anim->modelLods->currentModel;
        if (model != 0)
        {
            model->SetUniformScale(scale);
        }
    }
}

// FUNCTION: 0x007E9C70
void CCVisualEffect::SetTint(const Math::VectorUA4f *tint)
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject *model = anim->modelLods->currentModel;
        if (model != 0)
        {
            model->SetVariationTint(tint);
            return;
        }
    }
}
