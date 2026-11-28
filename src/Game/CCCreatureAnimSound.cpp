#include "CCCreature.h"
#include "MovementAnimController.h"
#include "AnimBase.h"
#include "SoundManager.h"
#include "SoundPlayParams.h"
#include "SoundEventInstance.h"

template <> ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();

extern "C" unsigned long __stdcall GetTickCount();

inline SoundPlayParams::SoundPlayParams()
{
    unk0 = 0;
}

static __forceinline SoundPlayParams *ControlledPlaybackParams(SoundPlayParams &params)
{
    params.occludable = 0;
    params.unk0 = 0xc;
    params.unk0C = 1;
    return &params;
}

inline __declspec(noinline) bool CCCreature::PlayMovementSoundInstance(SoundEventInstance *inst, void *name, void **out)
{
    if (inst == 0)
        return false;
    inst->occludable = 1;
    if (IsControlled())
        inst->occludable = 0;
    bool stopped = inst->Stop(0);
    ECBase::ECString path;
    if (!stopped || !inst->GetEventPath(&path) || (path != (ECBase::ECString *)name))
        stopped = inst->Resolve(*reinterpret_cast<const ECBase::ECString *>(name), false, false, 0);
    if (stopped)
    {
        {
            inst->SetParameter(&const_cast<ECBase::ECString &>(static_cast<const ECBase::ECString &>(L"walk/run")),
                               walkRunBlend, false);
        }
        if (inst->Start(0, true))
        {
            *out = inst->GetEvent();
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006B6290
bool CCCreature::PlayAnimationEventSound(void *animEvent)
{
    if (animEvent == 0)
        return false;
    AnimEvent *event = static_cast<AnimEvent *>(animEvent);
    unsigned int key[4] = {0};
    const unsigned id = event->type;
    SoundPlayParams params;

    switch (id)
    {
    case 0x11:
        if (!BuildMovementSoundKey(animEvent, key))
            return false;
        break;
    case 0xe:
        if (!BuildFootDownSoundKey(animEvent, key))
            return false;
        break;
    default:
        return false;
    case 0x12:
        MakeBodyfallSoundKey(key);
        break;
    case 10:
        BuildProjectileFireSoundKey(animEvent, key);
        break;
    case 9:
        BuildProjectileLoadSoundKey(animEvent, key);
        break;
    case 0x13:
        BuildSwishSoundKey(animEvent, key);
        break;
    case 3:
        BuildEquipSoundKey(animEvent, key, 1);
        break;
    case 4:
        BuildEquipSoundKey(animEvent, key, 0);
        break;
    case 5:
        BuildUnequipSoundKey(animEvent, key, 1);
        break;
    case 6:
        BuildUnequipSoundKey(animEvent, key, 0);
        break;
    case 7:
        MakeAbilityCastSoundKey(animEvent, key);
        break;
    case 1:
        BuildAttackImpactSoundKey(animEvent, key);
        break;
    case 0x14:
    case 0x1c: {
        const wchar_t *value = event->value;
        ECBase::ECString path(value);
        if (!path.empty())
        {
            params.unk0 = 4;
            params.unk0C = 1;
            SoundManager::Get()->PlayOnEmitter(&path, &soundEmitter, &params);
        }
        return true;
    }
    }

    ECBase::ECDynArray<ECBase::ECString> paths(0u);
    SoundManager::Get()->LookupSoundEventPaths(id, &paths, key);
    bool useSurfaceInstance = false;
    if (field950 == 0x9378fa6au)
        useSurfaceInstance = true;

    for (unsigned int index = 0; index < paths.size(); ++index)
    {
        void *handle = 0;
        switch (id)
        {
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
        case 0x13:
        case 0x15:
            if (IsControlled())
                SoundManager::Get()->PlayOnEmitter(paths.At(index), &soundEmitter2, ControlledPlaybackParams(params));
            else
                SoundManager::Get()->PlayOnEmitter(paths.At(index), &soundEmitter2, 0);
            break;
        default:
            if (IsControlled())
                SoundManager::Get()->PlayOnEmitter(paths.At(index), &soundEmitter, ControlledPlaybackParams(params));
            else
                SoundManager::Get()->PlayOnEmitter(paths.At(index), &soundEmitter, 0);
            break;
        case 0xe:
            if (useSurfaceInstance)
            {
                SoundEventInstance *inst = new SoundEventInstance;
                if (inst->Resolve(*static_cast<const ECBase::ECString *>(paths.At(index)), false, false, 0))
                {
                    {
                        ECBase::ECString parameterName(L"walk/run");
                        inst->SetParameter(&parameterName, walkRunBlend, false);
                    }
                    inst->PinProject(false);
                    soundEmitter.AttachInstance(inst);
                    if (inst->Start(0, true))
                        break;
                    {
                        SoundEventInstance *attached = inst;
                        soundEmitter.instances.RemoveValue(attached);
                    }
                }
                delete inst;
            }
            else
            {
                DWORD now = GetTickCount();
                if (SwingIsMainHand(animEvent))
                {
                    if (now - 560u > unk944)
                    {
                        if (PlayMovementSoundInstance(field_0x94C, paths.At(index), &handle))
                            unk944 = now;
                    }
                }
                else if (now - 560u > unk940)
                {
                    if (PlayMovementSoundInstance(field_0x948, paths.At(index), &handle))
                        unk940 = now;
                }
            }
            break;
        case 0x11: {
            DWORD now = GetTickCount();
            if (now - 260u > unk964)
            {
                if (unk968)
                {
                    if (PlayMovementSoundInstance(field_0x960, paths.At(index), &handle))
                    {
                        unk964 = now;
                        unk968 = !unk968;
                    }
                }
                else
                {
                    if (PlayMovementSoundInstance(field_0x95C, paths.At(index), &handle))
                    {
                        unk964 = now;
                        unk968 = !unk968;
                    }
                }
            }
            break;
        }
        }
        AnimBase *anim = GetAnimation();
        if (anim != 0)
        {
            const wchar_t *name = event->name;
            ECBase::ECString clipName(name);
            anim->KeepClipEventHandle(clipName, handle);
        }
    }
    return true;
}
