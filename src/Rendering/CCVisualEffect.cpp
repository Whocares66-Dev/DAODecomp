// The original translation unit of the object 0x007E9840..0x007EAE20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "SoundManager.h"
#include "SoundPlayParams.h"
#include "CCVisualEffect.h"
#include "AnimBaseVFX.h"
#include "AnimModelLods.h"
#include "CRules.h"
#include "SoundEventInstance.h"
#include "VisualEffectCache.h"
#include "GUI/GUIPaperdoll.h"

extern CRules *g_rules;

VisualEffectCache g_visualEffectCache;

#include "VisualEffectParams.h"
#include "AnimBase.h"
#include "FixedArray.h"
#include "Graphics/IBaseObject.h"
#include "ECBase/ECDynArray.h"

ECBase::ECString g_emptyWString;

namespace
{
typedef VisualEffectCache::VisualEffectEntry VisualEffectCacheEntry;

inline ECBase::ECString &ArrayElement(WStringArray &array, unsigned index)
{
    if (index >= array.count)
    {
        return g_emptyWString;
    }
    return array.items[index];
}

inline float &ArrayElement(FixedArray<float> &array, unsigned index)
{
    if (index >= array.count)
    {
        return FixedArray<float>::s_default;
    }
    return static_cast<float *>(array.data)[index];
}

inline const wchar_t *StringChars(const ECBase::ECString &text)
{
    return text.c_str();
}

inline Graphics::IBaseObject *CurrentModel(AnimBase *anim)
{
    return anim->modelLods->currentModel;
}

} // namespace

// FUNCTION: 0x007E9840
void VisualEffectParams::ReleaseTint()
{
    if (tint)
    {
        operator delete(tint);
        tint = 0;
    }
}

// FUNCTION: 0x007E9860
CCVisualEffect::CCVisualEffect(unsigned int ownerId) : CCObject(0x12, ownerId), owner(ownerId), crustTarget(-1)
{
    crustBound = 0;
    row = 0;
    phase = 0;
    durationSound = 0;
    CreateAnimBase(0x10);
}

// FUNCTION: 0x007E9910
void CCVisualEffect::ResetVisualState()
{
    if (SoundEventInstance *sound = durationSound)
    {
        delete sound;
        durationSound = 0;
    }
    CCObject::ResetVisualState();
}

// FUNCTION: 0x007E9950
void CCVisualEffect::PlayPhaseAnimation(unsigned short animationId)
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->PlayAnimationById(animationId, 1.0f, 0.0f, 1.0f, 3.0f, 0, true);
    }
}

// FUNCTION: 0x007E99A0
void CCVisualEffect::StopPhaseAnimation(unsigned short animationId)
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->StopAnimationById(animationId);
    }
}

// FUNCTION: 0x007E99D0
void CCVisualEffect::FadeOutPhaseAnimation(unsigned short animationId)
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->SetWeightById(animationId, 0.0f, 3.0f, 0);
    }
}

// FUNCTION: 0x007E9A10
void CCVisualEffect::SetPosition(const Math::Vector4f *pos)
{
    if (phase != 0)
    {
        CCObject::SetPosition(pos, false);
        AnimBase *anim = GetAnimation();
        if (anim != 0)
        {
            anim->SetPosition(reinterpret_cast<Vector3 *>(const_cast<Math::Vector4f *>(pos)));
        }
    }
    else
    {
        position.v = pos->v;
    }
}

// FUNCTION: 0x007E9A70
void CCVisualEffect::SetOrientation(const Math::Vector4f *value)
{
    if (phase != 0)
    {
        CCObject::SetOrientation(value);
        return;
    }
    orientation.v = value->v;
}

// FUNCTION: 0x007E9AB0
void CCVisualEffect::AddToScene(Graphics::ISceneInstance *scene)
{
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->AddToScene(scene);
    }
}

// FUNCTION: 0x007E9AD0
int CCVisualEffect::GetStopMode()
{
    if (AnimationLength(501) <= 0 && AnimationLength(502) > 0)
    {
        return 1;
    }
    return 2;
}

// From src/Game/0x007E9B50_VisualEffectParams_SetTint.cpp
// FUNCTION: 0x007E9B50
void VisualEffectParams::SetTint(void *rgba)
{
    if (this->tint == 0)
    {
        this->tint = (Math::VectorUA4f *)operator new(0x10);
    }
    this->tint->Math::VectorUA4f::VectorUA4f(rgba);
}

// FUNCTION: 0x007E9B80
void CCVisualEffect::AIUpdate(float dt)
{
    if (durationSound != 0)
    {
        Math::Vector4f pos(position.x, position.y, position.z);
        AnimBase *anim = GetAnimation();
        if (anim != 0 && pos.x == 0.0f && pos.y == 0.0f)
        {
            Math::Vector4f modelPosition;
            pos.v = anim->GetPosition(&modelPosition)->v;
        }
        durationSound->Set3DPosition(&pos);
    }
}

// FUNCTION: 0x007E9C10
void CCVisualEffect::UnloadModel()
{
    AnimBase *anim = GetAnimation();
    if (anim != 0 && anim->modelLods->currentModel != 0)
    {
        anim->Unload();
    }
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

// FUNCTION: 0x007E9CA0
int CCVisualEffect::GetRowPriority(unsigned int rowId)
{
    int result = 0;
    C2DASource *table = g_rules->gdaStore->FindTable(8);
    if (table != 0)
    {
        table->GetIntByRowId(rowId, 0x76e5bbcb, &result);
    }
    return result;
}

// FUNCTION: 0x007E9CE0
ECBase::ECString &CCVisualEffect::GetImpactSoundName()
{
    unsigned int key = row;
    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
    return entry->impactSound;
}

// FUNCTION: 0x007E9D00
float CCVisualEffect::GetImpactSoundVolume()
{
    unsigned int key = row;
    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
    return entry->impactSoundVolume;
}

// FUNCTION: 0x007E9D20
float CCVisualEffect::GetImpactSoundPitch()
{
    unsigned int key = row;
    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
    return entry->impactSoundPitch;
}

// FUNCTION: 0x007E9D40
ECBase::ECString &CCVisualEffect::GetDurationSoundName()
{
    unsigned int key = row;
    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
    return entry->durationSound;
}

// FUNCTION: 0x007E9D60
float CCVisualEffect::GetDurationSoundVolume()
{
    unsigned int key = row;
    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
    return entry->durationSoundVolume;
}

// FUNCTION: 0x007E9D80
float CCVisualEffect::GetDurationSoundPitch()
{
    unsigned int key = row;
    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
    return entry->durationSoundPitch;
}

// FUNCTION: 0x007E9DA0
ECBase::ECString &CCVisualEffect::GetCessationSoundName()
{
    unsigned int key = row;
    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
    return entry->cessationSound;
}

// FUNCTION: 0x007E9DC0
float CCVisualEffect::GetCessationSoundVolume()
{
    unsigned int key = row;
    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
    return entry->cessationSoundVolume;
}

// FUNCTION: 0x007E9DE0
float CCVisualEffect::GetCessationSoundPitch()
{
    unsigned int key = row;
    VisualEffectCache::VisualEffectEntry *entry =
        static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key));
    return entry->cessationSoundPitch;
}

// From src/Rendering/0x007E9E00_VisualEffectCache_VisualEffectEntry_Load.cpp
// FUNCTION: 0x007E9E00
void VisualEffectCache::VisualEffectEntry::Load()
{
    C2DASource *t = g_rules->gdaStore->FindTable(8);
    if (t != 0)
    {
        int a = 0, b = 0, c = 0;
        t->GetIntByRowId(key, 0xbb94f826, &a);
        t->GetIntByRowId(key, 0xb7c35e1b, &b);
        t->GetIntByRowId(key, 0xadbb18bd, &c);
        unk0C = (a > 0 || b > 0 || c > 0) ? 1 : 0;
        t->GetBoolByRowId(key, 0x5c35c9c5, &pauseAnimate);
        t->GetBoolByRowId(key, 0xbe06f2ef, reinterpret_cast<unsigned char *>(&crustEffect));
        t->GetBoolByRowId(key, 0x9e459c07, &fixedOrientation);
        t->GetStringByRowId(key, 0x1109e419, &blendTreeName);
        t->GetStringByRowId(key, 0xf2692253, &tint);
        unsigned int k = key;
        if (t->GetStringByRowId(k, 0x14169941, &impactSound) && !impactSound.empty())
        {
            t->GetFloatByRowId(key, 0x4f23f2a0, &impactSoundVolume);
            t->GetFloatByRowId(key, 0xf068b861, &impactSoundPitch);
        }
        unsigned int k2 = key;
        if (t->GetStringByRowId(k2, 0x17fb7406, &durationSound) && !durationSound.empty())
        {
            t->GetFloatByRowId(key, 0x1ce8f87b, &durationSoundVolume);
            t->GetFloatByRowId(key, 0x6e4ae829, &durationSoundPitch);
        }
        unsigned int k3 = key;
        if (t->GetStringByRowId(k3, 0x896c1d4f, &cessationSound) && !cessationSound.empty())
        {
            t->GetFloatByRowId(key, 0xbb9bd79b, &cessationSoundVolume);
            t->GetFloatByRowId(key, 0x66974335, &cessationSoundPitch);
        }
        WStringArray *m = &modelNames;
        m->Resize(3);
        FixedArray<float> *s = &sizes;
        s->Resize(3);
        ECBase::ECString *w = &g_emptyWString;
        if (m->count > 0)
            w = m->items;
        t->GetStringByRowId(key, 0xe2c28829, w);
        float *f = &FixedArray<float>::s_default;
        if (s->count > 0)
            f = s->Data();
        t->GetFloatByRowId(key, 0x514cc359, f);
        f = &FixedArray<float>::s_default;
        if (s->count > 0)
            f = s->Data();
        if (*f > 0.0f)
        {
            if (m->count <= 1)
                w = &g_emptyWString;
            else
                w = m->items + 1;
            t->GetStringByRowId(key, 0xc9efdbea, w);
            if (s->count <= 1)
                f = &FixedArray<float>::s_default;
            else
                f = s->Data() + 1;
            t->GetFloatByRowId(key, 0x7a61909a, f);
            if (m->count <= 2)
                w = &g_emptyWString;
            else
                w = m->items + 2;
            t->GetStringByRowId(key, 0xd0f4eaab, w);
            if (s->count <= 2)
                f = &FixedArray<float>::s_default;
            else
                f = s->Data() + 2;
            t->GetFloatByRowId(key, 0x637aa1db, f);
        }
    }
}

// FUNCTION: 0x007EA110
CCVisualEffect::~CCVisualEffect()
{
    UnloadModel();
    if (SoundEventInstance *sound = durationSound)
    {
        delete sound;
        durationSound = 0;
    }
}

// FUNCTION: 0x007EA1C0
bool CCVisualEffect::LoadModel(const ECBase::ECString &modelName, Graphics::IBaseObject *crustTarget, bool crustEffect)
{
    AnimBaseVFX *anim = static_cast<AnimBaseVFX *>(GetAnimation());
    if (anim->modelLods->currentModel != 0)
    {
        anim->Unload();
    }
    unsigned int modelOwner = CGameObject_data.Get();
    unsigned int modelId = CGameObject_data.Get();
    return anim->LoadModel(const_cast<ECBase::ECString *>(&modelName), modelId, modelOwner, 0, crustTarget,
                           crustEffect);
}

namespace
{
struct PhaseAnimation
{
    unsigned int phase;
    unsigned short animationId;
};

static const PhaseAnimation s_phaseAnimationTable[6] = {{0, 0}, {1, 500}, {2, 502}, {3, 501}, {4, 503}, {5, 0}};

inline bool HasAnimationNamed(const ECBase::ECString &name, CCVisualEffect *effect, unsigned short animationId)
{
    return effect->GetAnimation()->HasAnimationById(animationId, const_cast<ECBase::ECString *>(&name));
}

} // namespace

// FUNCTION: 0x007EA220
void CCVisualEffect::PlayPhaseSound(int phase)
{
    bool is9 = g_clientExoApp->GetGameMode() == 9;
    if (phase == this->phase)
    {
        return;
    }
    if (is9)
    {
        return;
    }
    if (durationSound != 0)
    {
        durationSound->Stop(0);
    }

    Math::Vector4f animationPosition;
    Math::Vector4f pos;
    pos.x = position.x;
    pos.y = position.y;
    pos.z = position.z;
    AnimBase *anim = static_cast<SEffectsHolder &>(*this).GetAnimation();
    if (anim != 0 && pos.x == 0.0f && pos.y == 0.0f)
    {
        Math::Vector4f *p = anim->GetPosition(&animationPosition);
        pos.v = p->v;
    }
    switch (phase)
    {
    case 2: {
        unsigned int key = row;
        const ECBase::ECString &sound =
            static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key))->impactSound;
        if (sound.empty())
        {
            return;
        }
        SoundPlayParams params;
        params.volume = GetImpactSoundVolume();
        params.pitch = GetImpactSoundPitch();
        params.flags = 3;
        SoundManager::Get()->PlayOneShot(&GetImpactSoundName(), &pos, false, &params);
    }
    break;
    case 3:
        if (durationSound == 0)
        {
            durationSound = new SoundEventInstance();
            if (durationSound->Resolve(GetDurationSoundName(), false, false, 0))
            {
                durationSound->SetVolume(GetDurationSoundVolume());
                durationSound->SetPitchOffset(GetDurationSoundPitch());
            }
            else
            {
                SoundEventInstance *snd = durationSound;
                if (snd != 0)
                {
                    delete snd;
                    durationSound = 0;
                }
            }
        }
        if (durationSound != 0)
        {
            durationSound->Set3DPosition(&pos);
            durationSound->Start(0, false);
        }
        break;
    case 4: {
        unsigned int key = row;
        const ECBase::ECString &sound =
            static_cast<VisualEffectCache::VisualEffectEntry *>(g_visualEffectCache.GetEntry(key))->cessationSound;
        if (sound.empty())
        {
            return;
        }
        SoundPlayParams params;
        params.volume = GetCessationSoundVolume();
        params.pitch = GetCessationSoundPitch();
        params.flags = 3;
        SoundManager::Get()->PlayOneShot(&GetCessationSoundName(), &pos, false, &params);
    }
    break;
    }
}

// FUNCTION: 0x007EA550
bool CCVisualEffect::LoadFromRow(const VisualEffectParams &params, Graphics::IBaseObject *crustTarget, float size)
{
    const VisualEffectParams *desc = &params;
    row = desc->row;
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
    name = name.Trim(L" 	");
    unsigned crustKey = row;
    VisualEffectCacheEntry *crustEntry = static_cast<VisualEffectCacheEntry *>(g_visualEffectCache.GetEntry(crustKey));
    bool crust = crustEntry->crustEffect;
    if (crust == true && !crustTarget)
        return false;
    if (!LoadModel(name, crustTarget, crust))
        return false;
    if (IsLogSuppressed())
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

// FUNCTION: 0x007EAB50
bool CCVisualEffect::SetPhase(int phase)
{
    bool result = false;
    unsigned short animationId = 0;
    unsigned int i = 6;
    do
    {
        --i;
        if (s_phaseAnimationTable[i].phase == static_cast<unsigned int>(phase))
        {
            animationId = s_phaseAnimationTable[i].animationId;
            break;
        }
    } while (i > 0);
    if (HasAnimationNamed(L"", this, animationId))
    {
        PlayPhaseSound(phase);
        this->phase = phase;
        PlayPhaseAnimation(animationId);
        result = true;
    }
    vf64();
    return result;
}

// FUNCTION: 0x007EAC30
int CCVisualEffect::AdvancePhase()
{
    int p = phase;
    bool ok;
    if (p == 0)
    {
        ok = SetPhase(1);
        if (ok)
            goto done;
        goto stage2;
    }
    if (p != 1)
        goto stage3;
stage2:
    ok = SetPhase(2);
    if (ok == 1)
    {
        StopPhaseAnimation(500);
        goto done;
    }
    if (ok)
        goto done;
stage3:
    if (p == 0 || p == 1 || p == 2)
    {
        ok = SetPhase(3);
        if (ok == 1)
        {
            StopPhaseAnimation(500);
            StopPhaseAnimation(502);
            goto done;
        }
        if (ok)
            goto done;
    }
    if (p == 0 || p == 1 || p == 3 || p == 2)
    {
        ok = SetPhase(4);
        if (ok == 1)
        {
            StopPhaseAnimation(500);
            StopPhaseAnimation(502);
            FadeOutPhaseAnimation(501);
            goto done;
        }
        if (ok)
            goto done;
    }
    phase = 5;
done:
    return phase;
}

// From
// src/Rendering/0x007EAD30_VisualEffectCache_VisualEffectEntry_VisualEffectEntry.cpp
// FUNCTION: 0x007EAD30
VisualEffectCache::VisualEffectEntry::VisualEffectEntry()
{
    durationSoundVolume = 0.0f;
    unk0C = 0;
    durationSoundPitch = 0.0f;
    pauseAnimate = 0;
    impactSoundVolume = 0.0f;
    crustEffect = 0;
    impactSoundPitch = 0.0f;
    fixedOrientation = 0;
    cessationSoundVolume = 0.0f;
    cessationSoundPitch = 0.0f;
}

// FUNCTION: 0x007EAE20
VisualEffectCache::VisualEffectEntry *VisualEffectCache::CreateEntry()
{
    return new VisualEffectEntry();
}

// FUNCTION: 0x007EAE90 VisualEffectCache::VisualEffectEntry::~VisualEffectEntry
