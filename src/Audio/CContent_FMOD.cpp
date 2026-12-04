void __cdecl operator delete(void *) throw();
#include "EclipsePrivate/CContent_FMOD.h"
#include "EclipsePrivate/CategoryData.h"

FMOD_RESULT F_CALLBACK FMODEventCallback(FMOD_EVENT *event, FMOD_EVENT_CALLBACKTYPE type, void *param1, void *param2,
                                         void *userdata);

#include "Math/Vector3.h"
#include <stddef.h>

bool GetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int *posMs);

bool SetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int ms);

void __cdecl operator delete(void *) throw();

extern FMOD::EventSystem *g_fmodEventSystem;
unsigned char g_fmodUp;

inline bool FmodReady()
{
    return g_fmodEventSystem != 0 && g_fmodUp != 0;
}

extern FMOD::System *g_fmodSystem;

bool __cdecl GetChannelGroupSoundLengthMs(FMOD::ChannelGroup *channelGroup, unsigned int *outLengthMs);

void *__cdecl memset(void *dst, int value, unsigned int count);

bool __cdecl FindReverbChannelGroupIndex(const ECBase::ECString &name, unsigned int *index);

extern "C" void _ReadWriteBarrier();

extern unsigned char g_fmodUp;

namespace
{
typedef EclipsePrivate::CContent_FMOD StdLayoutClass0;
typedef char StdOffset0_wsA[offsetof(StdLayoutClass0, reverbPresetName) == 0x70 ? 1 : -1];
typedef char StdOffset0_categoryName[offsetof(StdLayoutClass0, categoryName) == 0x8C ? 1 : -1];
typedef char StdOffset0_event[offsetof(StdLayoutClass0, event) == 0xA8 ? 1 : -1];
typedef char StdOffset0_soundDefName[offsetof(StdLayoutClass0, soundDefName) == 0xAC ? 1 : -1];
typedef char StdOffset0_soundDefIndex[offsetof(StdLayoutClass0, soundDefIndex) == 0xC8 ? 1 : -1];
typedef char StdOffset0_bypassReverb[offsetof(StdLayoutClass0, bypassReverb) == 0xCC ? 1 : -1];
typedef char StdOffset0_useEventCallback[offsetof(StdLayoutClass0, useEventCallback) == 0xCD ? 1 : -1];
typedef char StdOffset0_pad_00CE[offsetof(StdLayoutClass0, pad_00CE) == 0xCE ? 1 : -1];
typedef char StdOffset0_basePitch[offsetof(StdLayoutClass0, basePitch) == 0xD0 ? 1 : -1];
typedef char StdOffset0_volumeScale[offsetof(StdLayoutClass0, volumeScale) == 0xD4 ? 1 : -1];
typedef char StdOffset0_pitchOffset[offsetof(StdLayoutClass0, pitchOffset) == 0xD8 ? 1 : -1];
typedef char StdOffset0_unkDC[offsetof(StdLayoutClass0, unkDC) == 0xDC ? 1 : -1];
} // namespace

// FUNCTION: 0x005BE6A0
static bool SetEventReverbInstance(FMOD::Event *event, int instance)
{
    if (!event)
        return false;

    FMOD_REVERB_CHANNELPROPERTIES props;
    memset(&props, 0, sizeof(props));
    props.Flags = FMOD_REVERB_CHANNELFLAGS_DIRECTHFAUTO | FMOD_REVERB_CHANNELFLAGS_ROOMAUTO |
                  FMOD_REVERB_CHANNELFLAGS_ROOMHFAUTO | FMOD_REVERB_CHANNELFLAGS_INSTANCE0 |
                  FMOD_REVERB_CHANNELFLAGS_INSTANCE1 | FMOD_REVERB_CHANNELFLAGS_INSTANCE2 |
                  FMOD_REVERB_CHANNELFLAGS_INSTANCE3;
    props.Room = -10000;
    FMOD_RESULT res = event->setReverbProperties(&props);

    props.Flags &= ~(FMOD_REVERB_CHANNELFLAGS_INSTANCE0 | FMOD_REVERB_CHANNELFLAGS_INSTANCE1 |
                     FMOD_REVERB_CHANNELFLAGS_INSTANCE2 | FMOD_REVERB_CHANNELFLAGS_INSTANCE3);
    props.Room = 0;
    if (instance >= 0)
    {
        switch (instance)
        {
        case 0:
            props.Flags |= FMOD_REVERB_CHANNELFLAGS_INSTANCE0;
            break;
        case 1:
            props.Flags |= FMOD_REVERB_CHANNELFLAGS_INSTANCE1;
            break;
        case 2:
            props.Flags |= FMOD_REVERB_CHANNELFLAGS_INSTANCE2;
            break;
        case 3:
            props.Flags |= FMOD_REVERB_CHANNELFLAGS_INSTANCE3;
            break;
        }
        res = event->setReverbProperties(&props);
    }
    return res == FMOD_OK;
}

// From src/Audio/0x005BE8E0_EclipsePrivate_CContent_FMOD_GetEventProperties.cpp
// FUNCTION: 0x005BE8E0
bool EclipsePrivate::CContent_FMOD::GetEventProperties(int *out, bool flag)
{
    int i;
    int count = 0;
    int result;
    int lc;
    if (event != 0)
    {
        result = event->getNumProperties(&count);
        if (result == 0)
        {
            for (i = 0; i < count; ++i)
            {
                switch (i)
                {
                case 0:
                    event->getPropertyByIndex(0, out, flag);
                    break;
                case 1:
                    event->getPropertyByIndex(1, out + 1, flag);
                    break;
                default:
                    break;
                case 3:
                    event->getPropertyByIndex(3, out + 2, flag);
                    break;
                case 0xb:
                    event->getPropertyByIndex(0xb, out + 3, flag);
                    break;
                case 0xc:
                    event->getPropertyByIndex(0xc, out + 4, false);
                    break;
                case 0xe: {
                    int la;
                    out[5] = 0;
                    event->getPropertyByIndex(0xe, &la, flag);
                    if (la & 0x10)
                    {
                        out[5] = 1;
                    }
                    break;
                }
                case 0x10: {
                    unsigned int lb;
                    *(float *)&out[7] = -1.0f;
                    *(float *)&out[8] = -1.0f;
                    event->getPropertyByIndex(0x10, &lb, flag);
                    if ((lb & 0x100000) != 0)
                    {
                        out[6] = 1;
                    }
                    else
                    {
                        out[6] = ~(lb >> 0x14) & 2;
                    }
                    event->getPropertyByIndex(0x11, out + 7, flag);
                    event->getPropertyByIndex(0x12, out + 8, flag);
                    break;
                }
                case 0x13:
                    out[9] = 0;
                    event->getPropertyByIndex(0x13, &lc, flag);
                    if (lc == 0x40000)
                    {
                        out[9] = 1;
                    }
                    break;
                case 0x14:
                    event->getPropertyByIndex(0x14, out + 10, flag);
                    break;
                case 0x15:
                    event->getPropertyByIndex(0x15, out + 11, flag);
                    break;
                case 0x16:
                    event->getPropertyByIndex(0x16, out + 12, flag);
                    break;
                case 0x19:
                    event->getPropertyByIndex(0x19, out + 13, flag);
                    break;
                case 0x24:
                    event->getPropertyByIndex(0x24, out + 17, flag);
                    break;
                case 0x25:
                    event->getPropertyByIndex(0x25, out + 18, flag);
                    break;
                case 0x22:
                    event->getPropertyByIndex(0x22, out + 15, flag);
                    break;
                case 0x26:
                    event->getPropertyByIndex(0x26, out + 16, flag);
                    break;
                case 0x2b:
                    event->getPropertyByIndex(0x2b, out + 19, flag);
                    break;
                case 0x1b:
                    event->getPropertyByIndex(0x1b, out + 14, flag);
                    break;
                }
            }
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BEC30_EclipsePrivate_CContent_FMOD_SetEventProperties.cpp
// FUNCTION: 0x005BEC30
bool EclipsePrivate::CContent_FMOD::SetEventProperties(const PropArgs *a)
{
    int count = 0;
    if (event != 0 && event->getNumProperties(&count) == 0)
    {
        for (int i = 0; i < count; ++i)
        {
            switch (i)
            {
            case 1: {
                float tmp = -1.0f;
                event->getPropertyByIndex(i, &tmp, 1);
                if (tmp != a->f4)
                    event->setPropertyByIndex(i, (void *)&a->f4, 1);
                break;
            }
            case 0x12: {
                int flags;
                event->getPropertyByIndex(0x10, &flags, 1);
                float v = a->f20;
                if (flags & 0x4000000)
                {
                    float one = 1.0f;
                    event->getPropertyByIndex(i, &one, 0);
                    v = v / one;
                }
                event->setPropertyByIndex(i, &v, 1);
                break;
            }
            case 0x11: {
                float zero = 0.0f;
                if (a->f1C >= zero)
                    event->setPropertyByIndex(i, (void *)&a->f1C, 1);
                break;
            }
            case 3:
                event->setPropertyByIndex(i, (void *)&a->f8, 1);
                basePitch = a->f8;
                break;
            case 0x24: {
                int v = 0;
                event->getPropertyByIndex(i, &v, 1);
                if (v != a->f44)
                {
                    event->stop(1);
                    event->setPropertyByIndex(i, (void *)&a->f44, 1);
                }
                break;
            }
            case 0x25: {
                int v = 0;
                event->getPropertyByIndex(i, &v, 1);
                if (v != a->f48)
                {
                    event->stop(1);
                    event->setPropertyByIndex(i, (void *)&a->f48, 1);
                }
                break;
            }
            case 0x14:
                event->setPropertyByIndex(i, (void *)&a->f28, 1);
                break;
            case 0x15:
                event->setPropertyByIndex(i, (void *)&a->f2C, 1);
                break;
            case 0x16:
                event->setPropertyByIndex(i, (void *)&a->f30, 1);
                break;
            case 0xb:
                event->setPropertyByIndex(i, (void *)&a->fC, 1);
                break;
            case 0x19:
                event->setPropertyByIndex(i, (void *)&a->f34, 1);
                break;
            case 0x13: {
                int mode = 0x80000;
                if (a->f24 == 1)
                    mode = 0x40000;
                event->setPropertyByIndex(i, &mode, 1);
            }
            break;
            }
        }
        return true;
    }
    return false;
}

// From src/Audio/0x005BEED0_EclipsePrivate_CContent_FMOD_CContent_FMOD.cpp
// FUNCTION: 0x005BEED0
EclipsePrivate::CContent_FMOD::CContent_FMOD() : event(0)
{
    basePitch = 0.0f;
    unkDC = -1;
    volumeScale = 1.0f;
    soundDefIndex = -1;
    bypassReverb = 0;
    useEventCallback = 0;
    pitchOffset = 0.0f;
}

// From src/Audio/0x005BEF80_EclipsePrivate_CContent_FMOD_GetVolume.cpp
// FUNCTION: 0x005BEF80
float EclipsePrivate::CContent_FMOD::GetVolume()
{
    return volumeScale;
}

// From src/Audio/0x005BEF90_EclipsePrivate_CContent_FMOD_GetPitchOffset.cpp
// FUNCTION: 0x005BEF90
float EclipsePrivate::CContent_FMOD::GetPitchOffset()
{
    return pitchOffset;
}

// From src/Audio/0x005BEFA0_EclipsePrivate_CContent_FMOD_SetSoundDefIndex.cpp
// FUNCTION: 0x005BEFA0
void EclipsePrivate::CContent_FMOD::SetSoundDefIndex(int index, const ECBase::ECString &name)
{
    soundDefIndex = index;
    soundDefName = name;
}

// From src/Audio/0x005BEFC0_EclipsePrivate_CContent_FMOD_GetSoundDefIndex.cpp
// FUNCTION: 0x005BEFC0
void EclipsePrivate::CContent_FMOD::GetSoundDefIndex(int *index, ECBase::ECString &name)
{
    *index = soundDefIndex;
    name = soundDefName;
}

// From
// src/Audio/0x005BEFE0_EclipsePrivate_CContent_FMOD_SetReverbPresetName.cpp
// FUNCTION: 0x005BEFE0
void EclipsePrivate::CContent_FMOD::SetReverbPresetName(const ECBase::ECString &name)
{
    reverbPresetName = name;
}

// From src/Audio/0x005BEFF0_EclipsePrivate_CContent_FMOD_GetEvent.cpp
// FUNCTION: 0x005BEFF0
int EclipsePrivate::CContent_FMOD::GetEvent()
{
    return (int)event;
}

// From src/Audio/0x005BF0B0_EclipsePrivate_CContent_FMOD_SetCallback.cpp
// FUNCTION: 0x005BF0B0
bool EclipsePrivate::CContent_FMOD::SetCallback(bool enable)
{
    if (event != 0)
    {
        int result;
        if (enable)
        {
            result = event->setCallback(FMODEventCallback, this);
        }
        else
        {
            result = event->setCallback(0, 0);
        }
        if (result == 0)
        {
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BF0F0_EclipsePrivate_CContent_FMOD_GetCategoryName.cpp
// FUNCTION: 0x005BF0F0
void EclipsePrivate::CContent_FMOD::GetCategoryName(ECBase::ECString &outName) const
{
    outName = categoryName;
}

// From
// src/Audio/0x005BF110_EclipsePrivate_CContent_FMOD_RemoveCallbackAndStop.cpp
// FUNCTION: 0x005BF110
void EclipsePrivate::CContent_FMOD::RemoveCallbackAndStop()
{
    SetCallback(false);
    Stop(false);
}

// From src/Audio/0x005BF130_EclipsePrivate_CContent_FMOD_Play.cpp
// FUNCTION: 0x005BF130
bool EclipsePrivate::CContent_FMOD::Play(bool startPaused)
{
    if (!g_fmodEventSystem)
        return false;
    if (!g_fmodUp)
        return false;
    {
        if (useEventCallback)
        {
            SetCallback(true);
        }
        else
        {
            SetCallback(false);
        }
        ApplyVolumeAndPitch();
        Set3DPosition((const float *)&position);
        Set3DOrientation((const float *)&orientation);
        Set3DVelocity((const float *)&velocity);
        if (startPaused)
        {
            event->setPaused(true);
        }
        bypassReverb = 0;
        FMOD::EventGroup *group;
        char *name;
        if (event->getParentGroup(&group) == 0 && group->getInfo(0, &name) == 0)
        {
            ECBase::ECString s(name);
            if (s == L"gui" || s == L"music" || s == L"master")
            {
                bypassReverb = 1;
            }
        }
        if (event->start())
        {
            event = 0;
            return false;
        }
        ApplyReverbInstance();
        return true;
    }
}

// From src/Audio/0x005BF530_EclipsePrivate_CContent_FMOD_Stop.cpp
// FUNCTION: 0x005BF530
bool EclipsePrivate::CContent_FMOD::Stop(bool immediate)
{
    if (event == 0)
    {
        return false;
    }
    if (immediate)
    {
        IsPlaying(true);
    }
    if (event->stop(immediate) == 0)
    {
        return true;
    }
    return false;
}

// From src/Audio/0x005BF570_EclipsePrivate_CContent_FMOD_SetVolume.cpp
// FUNCTION: 0x005BF570
void EclipsePrivate::CContent_FMOD::SetVolume(float volume)
{
    volumeScale = volume;
}

// From src/Audio/0x005BF580_EclipsePrivate_CContent_FMOD_SetPitchOffset.cpp
// FUNCTION: 0x005BF580
void EclipsePrivate::CContent_FMOD::SetPitchOffset(float offset)
{
    pitchOffset = offset;
}

// From src/Audio/0x005BF590_EclipsePrivate_CContent_FMOD_HasEvent.cpp
// FUNCTION: 0x005BF590
bool EclipsePrivate::CContent_FMOD::HasEvent(bool anyState)
{
    if (event == 0)
    {
        return false;
    }
    if (anyState)
    {
        return true;
    }
    FMOD_EVENT_STATE state;
    if (event->getState(&state) != FMOD_OK)
    {
        return false;
    }
    bool r = (bool)(~((unsigned char)state >> 2) & 1); // FMOD_EVENT_STATE_ERROR (0x4), read from the low byte
    return r;
}

// From src/Audio/0x005BF5D0_EclipsePrivate_CContent_FMOD_IsReady.cpp
// FUNCTION: 0x005BF5D0
bool EclipsePrivate::CContent_FMOD::IsReady()
{
    if (event != 0)
    {
        FMOD_EVENT_STATE state;
        if (event->getState(&state) == FMOD_OK)
        {
            unsigned char s = (unsigned char)state;
            if (!(s & 6))
            {
                if (s & 1)
                    return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005BF600_EclipsePrivate_CContent_FMOD_FreeEvent.cpp
// FUNCTION: 0x005BF600
bool EclipsePrivate::CContent_FMOD::FreeEvent()
{
    if (event == 0)
        return true;
    FMOD::EventGroup *group;
    if (event->getParentGroup(&group) == FMOD_OK)
    {
        event->stop();
        if (group->freeEventData(event, true) == FMOD_OK)
        {
            event = 0;
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BF660_EclipsePrivate_CContent_FMOD_Set3DOrientation.cpp
// FUNCTION: 0x005BF660
void EclipsePrivate::CContent_FMOD::Set3DOrientation(const float *forward)
{
    float len = sqrtf((forward[0] * forward[0] + forward[1] * forward[1]) + forward[2] * forward[2]);
    struct
    {
        FMOD_VECTOR pos;
        struct
        {
            float x, y, z, w;
        } orient;
    } locals;
    __m128 o;
    if (!(len > 1.001 || len < 0.9999))
    {
        o = *(__m128 *)Vector3::Normalized((Vector3 *)&locals.orient, (const Vector3 *)forward);
    }
    else
    {
        locals.orient.x = 0.0f;
        locals.orient.y = -1.0f;
        locals.orient.z = 0.0f;
        o = *(__m128 *)&locals.orient;
    }
    *(__m128 *)&locals.orient = o;
    *(__m128 *)&orientation = o;
    if (HasEvent(true))
    {

        locals.pos.x = locals.orient.x;
        locals.pos.y = locals.orient.y;
        locals.pos.z = locals.orient.z;
        event->set3DAttributes(0, 0, &locals.pos);
    }
}

// From src/Audio/0x005BF740_EclipsePrivate_CContent_FMOD_Set3DVelocity.cpp
// FUNCTION: 0x005BF740
void EclipsePrivate::CContent_FMOD::Set3DVelocity(const float *v)
{
    velocity.v = _mm_load_ps(v);
    if (HasEvent(true))
    {
        FMOD_VECTOR local = {v[0], v[1], v[2]};
        event->set3DAttributes(0, &local, 0);
    }
}

// From
// src/Audio/0x005BF7A0_EclipsePrivate_CContent_FMOD_GetParameterInfoByIndex.cpp
// FUNCTION: 0x005BF7A0
bool EclipsePrivate::CContent_FMOD::GetParameterInfoByIndex(int index, ParamInfo *out)
{
    if (event != 0)
    {
        FMOD::EventParameter *param = 0;
        int r = event->getParameterByIndex(index, &param);
        if (r == 0)
        {
            param->getInfo(0, &out->name);
            param->getRange(&out->rangeMin, &out->rangeMax);
            param->getSeekSpeed(&out->seekSpeed);
            param->getValue(&out->value);
            param->getVelocity(&out->velocity);
            return true;
        }
    }
    return false;
}

// From
// src/Audio/0x005BF820_EclipsePrivate_CContent_FMOD_SetParameterByIndex.cpp
// FUNCTION: 0x005BF820
bool EclipsePrivate::CContent_FMOD::SetParameterByIndex(int index, const void *param)
{
    if (event != 0)
    {
        FMOD::EventParameter *p = 0;
        if (event->getParameterByIndex(index, &p) == 0)
        {
            const float *rec = (const float *)param;
            p->setSeekSpeed(rec[4]);
            p->setVelocity(rec[5]);
            p->setValue(rec[1]);
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005BF890_EclipsePrivate_CContent_FMOD_GetGroupName.cpp
// FUNCTION: 0x005BF890
bool EclipsePrivate::CContent_FMOD::GetGroupName(void *outName)
{
    FMOD::EventGroup *group;
    char *name;
    int idx;
    if (event != 0)
    {
        if (event->getParentGroup(&group) == FMOD_OK)
        {
            if (group->getInfo(&idx, &name) == FMOD_OK)
            {
                *(ECBase::ECString *)outName = name;
                return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005C0500_EclipsePrivate_CContent_FMOD_CContent_FMOD.cpp
// FUNCTION: 0x005C0500
EclipsePrivate::CContent_FMOD::~CContent_FMOD()
{
    RemoveCallbackAndStop();
}

// From src/Audio/0x005C0590_EclipsePrivate_CContent_FMOD_IsPlaying.cpp
// FUNCTION: 0x005C0590
bool EclipsePrivate::CContent_FMOD::IsPlaying(bool needChannels)
{
    if (HasEvent(false))
    {
        unsigned int state;
        if (event->getState(&state) == 0 && (state & 4) == 0 && (state & 8) != 0)
        {
            if (!needChannels)
            {
                return true;
            }
            if ((state & 0x10) != 0)
            {
                return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005C05E0_EclipsePrivate_CContent_FMOD_IsValid.cpp
// FUNCTION: 0x005C05E0
bool EclipsePrivate::CContent_FMOD::IsValid()
{
    return HasEvent(false) ? true : false;
}

// From
// src/Audio/0x005C05F0_EclipsePrivate_CContent_FMOD_GetPlaybackPositionMs.cpp
// FUNCTION: 0x005C05F0
bool EclipsePrivate::CContent_FMOD::GetPlaybackPositionMs(unsigned long long *outMs)
{
    FMOD::ChannelGroup *group;
    unsigned int pos;
    if (HasEvent(false))
    {
        if (event->getChannelGroup(&group) == FMOD_OK)
        {
            if (group != 0)
            {
                bool ok = GetChannelGroupPositionMs(group, &pos);
                if (ok)
                {
                    *outMs = pos;
                }
                return ok;
            }
        }
    }
    return false;
}

// From
// src/Audio/0x005C0660_EclipsePrivate_CContent_FMOD_SetPlaybackPositionMs.cpp
// FUNCTION: 0x005C0660
bool EclipsePrivate::CContent_FMOD::SetPlaybackPositionMs(unsigned long long ms)
{
    if (HasEvent(false))
    {
        FMOD::ChannelGroup *group;
        if (event->getChannelGroup(&group) == 0 && group != 0)
        {
            return SetChannelGroupPositionMs(group, (unsigned int)ms);
        }
    }
    return false;
}

// From src/Audio/0x005C06B0_EclipsePrivate_CContent_FMOD_GetPositionMs.cpp
// FUNCTION: 0x005C06B0
bool EclipsePrivate::CContent_FMOD::GetPositionMs(unsigned int *outMs)
{
    if (HasEvent(false))
    {
        FMOD_EVENT_INFO info;
        memset(&info, 0, sizeof(info));
        if (event->getInfo(0, 0, &info) == FMOD_OK)
        {
            *outMs = info.positionms;
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005C0710_EclipsePrivate_CContent_FMOD_GetInfo.cpp
// FUNCTION: 0x005C0710
bool EclipsePrivate::CContent_FMOD::GetInfo(float *audibility, int *numInstances, int *instancesActive)
{
    if (HasEvent(false))
    {
        FMOD_EVENT_INFO info;
        memset(&info, 0, sizeof(info));
        if (event->getInfo(0, 0, &info) == 0)
        {
            *audibility = info.audibility;
            if (numInstances != 0)
                *numInstances = info.numinstances;
            if (instancesActive != 0)
                *instancesActive = info.instancesactive;
            return true;
        }
    }
    return false;
}

// From
// src/Audio/0x005C0790_EclipsePrivate_CContent_FMOD_SetCustomRolloffMaxDistance.cpp
// FUNCTION: 0x005C0790
bool EclipsePrivate::CContent_FMOD::SetCustomRolloffMaxDistance(float maxDistance)
{
    if (HasEvent(false))
    {
        unsigned int flags;
        event->getPropertyByIndex(0x10, &flags, 1);
        if ((flags & 0x4000000) != 0)
        {
            float scale = 1.0f;
            event->getPropertyByIndex(0x12, &scale, 0);
            maxDistance = maxDistance / scale;
            int r = event->setPropertyByIndex(0x12, &maxDistance, 1);
            return r == 0;
        }
    }
    return false;
}

// From src/Audio/0x005C0820_EclipsePrivate_CContent_FMOD_Pause.cpp
// FUNCTION: 0x005C0820
bool EclipsePrivate::CContent_FMOD::Pause()
{
    if (!HasEvent(false))
    {
        return false;
    }
    int result = event->setPaused(1);
    return result == 0;
}

// From src/Audio/0x005C0850_EclipsePrivate_CContent_FMOD_Resume.cpp
// FUNCTION: 0x005C0850
bool EclipsePrivate::CContent_FMOD::Resume()
{
    if (!HasEvent(false))
        return false;
    int result = ((FMOD::Event *)event)->setPaused(0);
    return result == 0;
}

// From src/Audio/0x005C0880_EclipsePrivate_CContent_FMOD_Set3DPosition.cpp
// FUNCTION: 0x005C0880
void EclipsePrivate::CContent_FMOD::Set3DPosition(const float *pos)
{
    CContent::Set3DPosition(pos);
    if (HasEvent(true))
    {
        FMOD_VECTOR v;
        v.x = pos[0];
        v.y = pos[1];
        v.z = pos[2];
        event->set3DAttributes(&v, 0, 0);
    }
}

// From src/Audio/0x005C08D0_EclipsePrivate_CContent_FMOD_SetOcclusion.cpp
// FUNCTION: 0x005C08D0
void EclipsePrivate::CContent_FMOD::SetOcclusion(float directOcclusion, float reverbOcclusion)
{
    this->directOcclusion = directOcclusion;
    this->reverbOcclusion = reverbOcclusion;
    if (HasEvent(true))
    {
        event->set3DOcclusion(directOcclusion, reverbOcclusion);
    }
}

// From src/Audio/0x005C0910_EclipsePrivate_CContent_FMOD_Set3DPanLevel.cpp
// FUNCTION: 0x005C0910
void EclipsePrivate::CContent_FMOD::Set3DPanLevel(float level)
{
    panLevel = level;
    if (HasEvent(true))
    {
        event->setPropertyByIndex(0x19, &level, true);
    }
}

// FUNCTION: 0x005C1B40
bool EclipsePrivate::CContent_FMOD::ApplyReverbInstance()
{
    if (!HasEvent(false))
        return false;

    unsigned int index;
    int instance = 1;
    if (reverbPresetName.size() != 0)
    {
        if (FindReverbChannelGroupIndex(reverbPresetName, &index))
            instance = (int)index;
    }
    instance = instance - 1;
    if (bypassReverb != 0)
        instance = -1;
    if (eventPath.Find(L"audio_cat", 0) >= 0)
        return true;
    return SetEventReverbInstance(event, instance);
}

// From src/Audio/0x005C1C20_EclipsePrivate_CContent_FMOD_GetEventFromSystem.cpp
// FUNCTION: 0x005C1C20
bool EclipsePrivate::CContent_FMOD::GetEventFromSystem(int param_1)
{
    FMOD::EventSystem *piVar = g_fmodEventSystem;
    if (piVar == 0)
        return false;
    if (g_fmodUp == 0)
        return false;
    FMOD::Event *ev = 0;
    ECBase::PoolCharString name = eventPath.ToNarrow();
    FMOD_RESULT ok = piVar->getEvent(name.c_str(), param_1, &ev);
    if (param_1 == 4)
    {
        bool r = ok == 0;
        event = ev;
        return r;
    }
    if (ok != 0)
    {
        event = 0;
        return false;
    }
    FMOD::Event *old = event;
    unkDC = 0;
    if (old != 0)
        old->stop(0);
    event = ev;
    return true;
}

// From src/Audio/0x005C1D30_EclipsePrivate_CContent_FMOD_EnsureEventLoaded.cpp
// FUNCTION: 0x005C1D30
bool EclipsePrivate::CContent_FMOD::EnsureEventLoaded()
{
    if (!HasEvent(false))
    {
        if (!GetEventFromSystem(false))
            return false;
    }
    return true;
}

// From src/Audio/0x005C1D60_EclipsePrivate_CContent_FMOD_GetLengthMs.cpp
// FUNCTION: 0x005C1D60
bool EclipsePrivate::CContent_FMOD::GetLengthMs(unsigned long long *out, bool flag)
{
    if (!HasEvent(false))
        return false;
    FMOD::ChannelGroup *channelGroup;
    unsigned int lengthMs;
    event->getChannelGroup(&channelGroup);
    if (GetChannelGroupSoundLengthMs(channelGroup, &lengthMs))
    {
        *out = lengthMs;
        return true;
    }
    if (flag)
    {
        event->setPaused(1);
        if (event->start() == 0)
        {
            g_fmodSystem->update();
            bool ok = GetChannelGroupSoundLengthMs(channelGroup, &lengthMs);
            event->stop(1);
            event->setPaused(0);
            GetEventFromSystem(false);
            if (ok)
            {
                *out = lengthMs;
                return true;
            }
            return false;
        }
    }
    FMOD_EVENT_INFO info;
    memset(&info, 0, sizeof(info));
    if (event->getInfo(0, 0, &info) == FMOD_OK)
    {
        if (info.lengthms < 0)
        {
            *out = 0;
            return true;
        }
        *out = (unsigned long long)(long long)info.lengthms;
        return true;
    }
    return false;
}

// From src/Audio/0x005C1EB0_EclipsePrivate_CContent_FMOD_GetProperty.cpp
// FUNCTION: 0x005C1EB0
bool EclipsePrivate::CContent_FMOD::GetProperty(ECBase::ECString *name, void *value)
{
    if (event != 0)
    {
        ECBase::PoolCharString tmp = name->ToNarrow();
        int r = ((FMOD::Event *)((void *)event))->getProperty(tmp.c_str(), value, 1);
        if (r == 0)
            return true;
        return false;
    }
    return false;
}

// From src/Audio/0x005C1F80_EclipsePrivate_CContent_FMOD_GetParameter.cpp
// FUNCTION: 0x005C1F80
void *EclipsePrivate::CContent_FMOD::GetParameter(void *param)
{
    if (event != 0)
    {
        void *out = 0;
        ECBase::PoolCharString name = static_cast<ECBase::ECString *>(param)->ToNarrow();
        if (event->getParameter(name.c_str(), (FMOD::EventParameter **)&out) == 0)
        {
            return out;
        }
    }
    return 0;
}

// From src/Audio/0x005C32D0_EclipsePrivate_CContent_FMOD_IsAmbientVO.cpp
// FUNCTION: 0x005C32D0
bool EclipsePrivate::CContent_FMOD::IsAmbientVO(ECBase::ECString *param)
{
    if (!g_fmodUp)
        return false;
    _ReadWriteBarrier();
    ECBase::ECString *path = param;
    char *name;
    if (path->Find(L"/VO/", 0) > 0)
    {
        eventPath = *path;
        if (GetEventFromSystem(4))
        {
            FMOD::EventCategory *category;
            if (event->getCategory(&category) == 0)
            {
                if (category->getInfo(0, &name) == 0)
                {
                    if (strcmp(name, "CRambient_ss") == 0)
                        return true;
                    if (strcmp(name, "VOambient_ss") == 0)
                        return true;
                    if (strcmp(name, "VOambient") == 0)
                        return true;
                }
            }
        }
    }
    return false;
}

// From src/Audio/0x005C3390_EclipsePrivate_CContent_FMOD_LoadEvent.cpp
// FUNCTION: 0x005C3390
bool EclipsePrivate::CContent_FMOD::LoadEvent(const ECBase::ECString *name, bool flag, unsigned char b)
{
    FMOD::EventCategory *cat;
    if (g_fmodEventSystem != 0 && g_fmodUp)
    {
        soundDefIndex = -1;
        eventPath = *name;
        int needCh = 0;
        if (flag)
            needCh = 1;
        if (!GetEventFromSystem(needCh))
        {
            eventPath = ECBase::ECString();
            goto done;
        }
        {
            useEventCallback = b;
            name = 0;
            int r = event->getPropertyByIndex(0x25, &name, 0);
            if (!r && (int)name < 0x22)
            {
                name = (const ECBase::ECString *)0x22;
                event->setPropertyByIndex(0x25, &name, 0);
            }
            event->getPropertyByIndex(3, &basePitch, 0);
            r = event->getCategory(&cat);
            if (!r)
            {
                char *label;
                r = cat->getInfo(0, &label);
                if (!r)
                {
                    categoryName = label;
                }
            }
            return r == 0 ? 1 : 0;
        }
    }
done:
    return false;
}

// From src/Audio/0x005C3530_EclipsePrivate_CContent_FMOD_SetParameter.cpp
// FUNCTION: 0x005C3530
bool EclipsePrivate::CContent_FMOD::SetParameter(void *name, float value, bool seek)
{
    if (event != 0)
    {
        FMOD::EventParameter *p = (FMOD::EventParameter *)GetParameter(name);
        if (p != 0)
        {
            if (seek)
            {
                float *sp = (float *)&seek;
                if (p->getSeekSpeed(sp) == 0)
                {
                    p->setSeekSpeed(0.0f);
                    p->setValue(value);
                    p->setSeekSpeed(*sp);
                }
                return true;
            }
            return p->setValue(value) == 0;
        }
    }
    return false;
}

// From src/Audio/0x005C35B0_EclipsePrivate_CContent_FMOD_GetParameterIndex.cpp
// FUNCTION: 0x005C35B0
int EclipsePrivate::CContent_FMOD::GetParameterIndex(void *name)
{
    if (event != 0)
    {
        FMOD::EventParameter *p = (FMOD::EventParameter *)GetParameter(name);
        if (p != 0)
        {
            if (p->getInfo((int *)&name, 0) == 0)
                return (int)name;
        }
    }
    return -1;
}

// From
// src/Audio/0x005C3D10_EclipsePrivate_CContent_FMOD_ApplyVolumeAndPitch.cpp
// FUNCTION: 0x005C3D10
bool EclipsePrivate::CContent_FMOD::ApplyVolumeAndPitch()
{
    if (g_fmodEventSystem == 0)
        return false;
    if (!HasEvent(false))
        return false;
    float d;
    float a;
    float volume;
    float c;
    float pitch;
    volume = 1.0f;
    event->getVolume(&volume);
    a = 1.0f;
    c = 0.0f;
    d = 1.0f;
    WStringMap<CategoryData *>::FindResult r = g_audioCategoryTable.Find(categoryName);
    if (r.found)
    {
        CategoryData *n = g_audioCategoryTable.GetFoundValue(r);
        a = n->duckVolume;
        d = n->pitch;
        c = n->duckPitch;
    }
    if (volume != d * a * volumeScale)
    {
        a = d * a * volumeScale;
        event->setVolume(a);
    }
    pitch = 0.0f;
    int res = event->getPitch(&pitch, FMOD_EVENT_PITCHUNITS_RAW);
    if (pitch != basePitch + c + pitchOffset)
    {
        float newPitch = basePitch + c + pitchOffset;
        res = event->setPitch(newPitch, FMOD_EVENT_PITCHUNITS_RAW);
    }
    return res == 0;
}

WStringMap<EclipsePrivate::CategoryData *> g_audioCategoryTable(0);
