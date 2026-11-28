#include "CClientExoApp.h"
#include "SoundManager.h"
#include "SoundPlayParams.h"
#include "CCVisualEffect.h"

#include "AnimBaseVFX.h"
#include "AnimModelLods.h"
#include "CRules.h"
#include "SoundEventInstance.h"
#include "VisualEffectCache.h"

extern CRules *g_rules;
extern VisualEffectCache g_visualEffectCache;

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
void CCVisualEffect::SetOrientation(const __m128 *value)
{
    if (phase != 0)
    {
        CCObject::SetOrientation(value);
        return;
    }
    orientation.v = *value;
}

// FUNCTION: 0x007E9AB0
void CCVisualEffect::AddToScene(void *scene)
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
            pos.v = static_cast<Math::Vector4f *>(anim->GetPosition(&modelPosition))->v;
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

__forceinline bool HasAnimationNamed(const ECBase::ECString &name, CCVisualEffect *effect, unsigned short animationId)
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
        void *p = anim->GetPosition(&animationPosition);
        pos.v = static_cast<Math::Vector4f *>(p)->v;
    }
    switch (phase)
    {
    case 2: {
        unsigned int key = row;
        char *e = (char *)g_visualEffectCache.GetEntry(key) + 0x6c;
        if (*(int *)(e + 0x14) == 0)
        {
            return;
        }
        SoundPlayParams params;
        params.volume = GetImpactSoundVolume();
        params.pitch = GetImpactSoundPitch();
        params.unk0 = 3;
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
        char *e = (char *)g_visualEffectCache.GetEntry(key) + 0x90;
        if (*(int *)(e + 0x14) == 0)
        {
            return;
        }
        SoundPlayParams params;
        params.volume = GetCessationSoundVolume();
        params.pitch = GetCessationSoundPitch();
        params.unk0 = 3;
        SoundManager::Get()->PlayOneShot(&GetCessationSoundName(), &pos, false, &params);
    }
    break;
    }
}

// FUNCTION: 0x007EAB50
bool CCVisualEffect::SetPhase(int phase)
{
    static PhaseAnimation s_phaseAnimationTable[6] = {{0, 0}, {1, 500}, {2, 502}, {3, 501}, {4, 503}, {5, 0}};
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
