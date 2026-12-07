// The original translation unit of the object 0x005B5E70..0x005BDCE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AudioPCH.h"
#include "Math/MathEpsilon.h"
#ifndef WIN32
#define WIN32
#endif
#include <limits>
#include "SoundManager.h"
#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "Quaternion.h"
#include "CRules.h"
#include "SoundEventInstance.h"
#include "SoundEmitter.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "EclipsePrivate/CContentBank.h"
#include "MusicController.h"
#include "SoundPlayParams.h"
#include "EclipsePrivate/CContent_FMOD.h"
#include "SoundDuck.h"
#include "ECResMan/ResMan.h"
#include "MusicThemeWrapper.h"
#include "EclipsePrivate/CMusicThemeContent_FMOD.h"

extern const wchar_t *g_voiceCategoryNames[4];

extern ECBase::ECString g_allLinesListName;

static __forceinline ECBase::ECString *StringArgument(const ECBase::ECString &value)
{
    return const_cast<ECBase::ECString *>(&value);
}

struct __declspec(align(16)) Work
{
    Vector3 v;
    float gap0;
    Vector3 fwd;
    float gap[1];
    Vector3 up;
    Work()
    {
    }
};

extern CRules *g_rules;

extern "C" void __cdecl _invalid_parameter_noinfo();

template <class T> static __forceinline T &ElementOrDefault(ECBase::ECDynArray<T> &a, unsigned index)
{
    if (index < a.InlineSize())
        return a.RawFirst()[index];
    _ReadWriteBarrier();
    return ECBase::ECDynArray<T>::s_default;
}

template <class T> static __forceinline T CheckedElementOrZero(ECBase::ECDynArray<T> &a, unsigned index)
{
    if (index < a.InlineSize())
    {
        if (!(index < a.InlineSize()))
            _invalid_parameter_noinfo();
        return a[index];
    }
    return 0;
}

typedef ECBase::ECDynArray<SoundEventInstance *> InstanceVec;

class CCCreature;

namespace Audio
{
float __stdcall VolumeSliderToDecibels(float slider);

}

class Sub70
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int vf64();
};

namespace Audio
{
unsigned char __cdecl ShouldPlayMovementSound(CCCreature *creature);

}

float DAT_00c323bc = std::numeric_limits<float>::infinity();

double DAT_00c323c0 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACFEE0 `dynamic initializer for 'DAT_00c323bc''
// FUNCTION: 0x00ACFEF0 `dynamic initializer for 'DAT_00c323c0''

// FUNCTION: 0x00ACFF00 `dynamic initializer for 'g_allLinesListName''
// FUNCTION: 0x00AD6200 `dynamic atexit destructor for 'g_allLinesListName''
ECBase::ECString g_allLinesListName(L"all_lines_list");

// FUNCTION: 0x00ACFF20 `dynamic initializer for 'ECBase::ECDynArray<std::pair<ECBase::ECString,ECBase::ECString>>::s_default''
// FUNCTION: 0x00AD6280 `dynamic atexit destructor for 'ECBase::ECDynArray<std::pair<ECBase::ECString,ECBase::ECString>>::s_default''

static __forceinline ECBase::ECString *TrackArgument(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

typedef EclipsePrivate::CContentBank SoundProject;

// From src/Audio/0x005B5E70_SoundManager_GetListenerPosition.cpp
// FUNCTION: 0x005B5E70
Math::Vector4f *SoundManager::GetListenerPosition(Math::Vector4f *out)
{
    EclipsePrivate::CContentRenderer *r = renderer;
    if (r)
    {
        out->x = r->listenerPosition.x;
        out->y = r->listenerPosition.y;
        out->z = r->listenerPosition.z;
    }
    else
    {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    return (Math::Vector4f *)(out);
}

// From src/Audio/0x005B5EA0_SoundManager_GetCPUUsage.cpp
// FUNCTION: 0x005B5EA0
bool SoundManager::GetCPUUsage(float *dsp, float *stream, float *update, float *total)
{
    if (renderer != 0)
    {
        return renderer->GetCPUUsage(dsp, stream, update, total);
    }
    return false;
}

// From src/Audio/0x005B5EC0_SoundManager_GetMemoryStats.cpp
// FUNCTION: 0x005B5EC0
void SoundManager::GetMemoryStats(int *current, int *maximum)
{
    if (renderer == 0)
    {
        if (current != 0)
        {
            *current = -1;
        }
        if (maximum != 0)
        {
            *maximum = -1;
        }
        return;
    }
    renderer->GetMemoryStats(current, maximum);
}

// From src/Audio/0x005B5F00_SoundManager_StopEvent.cpp
// FUNCTION: 0x005B5F00
unsigned char SoundManager::StopEvent(void *event)
{
    if (renderer != 0)
    {
        return renderer->StopEvent(event);
    }
    return 0;
}

// FUNCTION: 0x005B5F20
bool SoundManager::LoadSoundSettings()
{
    CRules *r = g_rules;
    if (r)
    {
        GdaStore *store = r->gdaStore;
        if (store)
        {
            float fv;
            C2DASource *t = store->FindTable(0x111);
            if (!t)
                return false;
            {
                t->GetFloatByRowId(0, 0x3fc13de1, &settings.stealthVolumeDb);
                bool ok = t->GetFloatByRowId(1, 0x3fc13de1, &fv);
                if (ok)
                {
                    settings.listener.maxAmbientVoices = (int)fv;
                }
                ok = t->GetFloatByRowId(9, 0x3fc13de1, &fv);
                if (fv > 0.0f && ok)
                {
                    settings.enableAltAudioMode = 1;
                }
                t->GetFloatByRowId(0xe, 0x3fc13de1, &settings.conversationDistanceScale);
                ok = t->GetFloatByRowId(0xf, 0x3fc13de1, &fv);
                if (fv > 0.0f && ok)
                {
                    settings.usePcm16SoftwareOutput = 1;
                }
                ok = t->GetFloatByRowId(0x14, 0x3fc13de1, &fv);
                if (ok && (settings.output.limitSurroundTo51 = 0, fv > 0.0f))
                {
                    settings.output.limitSurroundTo51 = 1;
                }
                t->GetFloatByRowId(0x11, 0x3fc13de1, &settings.listener.listenerBalance);
                C2DASource *t2 = store->FindTable(0x112);
                if (!t2)
                    return false;
                {
                    t2->GetIntByRowId(0, 0x3fc13de1, &settings.output.softwareChannels);
                    t2->GetIntByRowId(1, 0x3fc13de1, &settings.output.maxEventChannels);
                    t2->GetIntByRowId(5, 0x3fc13de1, &settings.output.maxAdpcmCodecs);
                    t2->GetIntByRowId(6, 0x3fc13de1, &settings.output.maxMpegCodecs);
                    return t2->GetIntByRowId(10, 0x3fc13de1, &settings.output.streamBufferBytes);
                }
            }
        }
    }
    return false;
}

// From src/Audio/0x005B60D0_SoundManager_GetSpeakerModeName.cpp
// FUNCTION: 0x005B60D0
bool SoundManager::GetSpeakerModeName(ECBase::ECString *name)
{
    if (renderer != 0)
    {
        return renderer->GetSpeakerModeName(name);
    }
    return false;
}

// From src/Audio/0x005B60F0_SoundManager_GetOutputHandle.cpp
// FUNCTION: 0x005B60F0
void *SoundManager::GetOutputHandle()
{
    if (renderer != 0)
    {
        return renderer->GetOutputHandle();
    }
    return 0;
}

// From src/Audio/0x005B6110_Audio_DecibelsToGain.cpp
// FUNCTION: 0x005B6110
float SoundManager::DecibelsToGain(float decibels)
{
    float t = decibels / 20.0;
    float g = (float)pow(10.0, (double)t);
    *(volatile float *)&g = g;
    if (g <= 0.001f)
    {
        volatile float z = 0.0f;
        return z;
    }
    if (g > 1.0f)
    {
        volatile float o = 1.0f;
        return o;
    }
    return g;
}

// FUNCTION: 0x005B6180
bool __cdecl SoundEventInstance::LessByDistance(SoundEventInstance *a, SoundEventInstance *b)
{
    if (a->listenerDistance < b->listenerDistance)
        return true;
    return false;
}

// FUNCTION: 0x005B61B0
float SoundManager::VolumeSliderToDecibels(float slider)
{
    float result = -60.0f;
    if (slider > 9.99f)
    {
        result = 0.0f;
    }
    else
    {
        if (slider > 0.01f)
        {
            result = (float)((10.0 - slider) * -3.0);
        }
    }
    return result;
}

// From src/Audio/0x005B6210_SoundManager_SetCategory.cpp
// FUNCTION: 0x005B6210
bool SoundManager::SetCategory(void *name, float *gain, float *volume, float *pitch)
{
    if (renderer)
    {
        return renderer->SetCategory(*static_cast<const ECBase::ECString *>(name), gain, volume, pitch);
    }
    return false;
}

// From src/Audio/0x005B6230_SoundDuck_OnStop.cpp
// FUNCTION: 0x005B6230
void SoundDuck::OnStop()
{
    unk44 = true;
}

// From src/Audio/0x005B6240_SoundDuck_OnStart.cpp
// FUNCTION: 0x005B6240
void SoundDuck::OnStart()
{
    int s = state;
    eventStopped = 0;
    if (s != 1)
    {
        time = 0.0f;
    }
    if (s == 3 || s == 0 || s == 4)
    {
        state = 1;
    }
}

// VC8 uses this same-unit definition to keep the duck pointer in ECX across
// Update.
// FUNCTION: 0x005B6270
__declspec(noinline) bool SoundDuck::Update(float dt)
{
    switch (state)
    {
    case 3:
        time += dt;
        gainNow = gain + ((1.0f - gain) * time) / release;
        pitchNow = (1.0f - time / attack) * pitch;
        if (time > release)
        {
            state = 4;
            gainNow = 1.0f;
            pitchNow = 0.0f;
            return true;
        }
        break;
    case 2:
        if (eventStopped != 0)
        {
            time += dt;
            if (hold <= time)
            {
                state = 3;
                time = 0.0f;
                return false;
            }
        }
        break;
    case 1:
        time += dt;
        gainNow = 1.0f - ((1.0f - gain) * time) / attack;
        pitchNow = (time * pitch) / attack;
        if (time > attack)
        {
            state = 2;
            gainNow = gain;
            pitchNow = pitch;
            time = 0.0f;
        }
        break;
    }
    return false;
}

static __forceinline __m128 AddV(const __m128 &a, const __m128 &b)
{
    return _mm_add_ps(a, b);
}

// FUNCTION: 0x005B6390
bool SoundManager::SetListenerPosition(float *camera, float *player)
{
    float cx = camera[0];
    Math::Vector4f pos;
    pos.x = cx;
    pos.y = camera[1];
    pos.z = camera[2];
    bool result = false;
    if (player != 0)
    {
        float b = settings.listener.listenerBalance;
        __m128 pv = *(__m128 *)player;
        __m128 d = _mm_sub_ps(*(__m128 *)camera, pv);
        Math::Vector4f s;
        Math::Vector4f dd;
        _mm_store_ps(&dd.x, d);
        s.x = dd.x * b;
        s.y = dd.y * b;
        s.z = dd.z * b;
        _mm_store_ps(&pos.x, AddV(*(__m128 *)player, *(__m128 *)&s));
    }
    if (Vector3::NotEquals((const Vector3 *)&pos, (const Vector3 *)this))
    {
        listenerPosition.v = _mm_load_ps(&pos.x);
        result = true;
    }
    return result;
}

// From src/Audio/0x005B6440_SoundManager_FlushListenerPosition.cpp
// FUNCTION: 0x005B6440
bool SoundManager::FlushListenerPosition()
{
    EclipsePrivate::CContentRenderer *r = renderer;
    if (r != 0)
    {
        __declspec(align(16)) Vector3 p;
        p.x = r->listenerPosition.x;
        p.y = r->listenerPosition.y;
        p.z = r->listenerPosition.z;
        if (Vector3::NotEquals((const Vector3 *)this, (const Vector3 *)&p))
        {
            renderer->SetListenerPosition((const float *)this);
            return true;
        }
    }
    return false;
}

// From src/Audio/0x005B64A0_SoundManager_SetListenerOrientation.cpp
// FUNCTION: 0x005B64A0
void SoundManager::SetListenerOrientation(const float *forward, const float *up)
{
    if (renderer)
    {
        renderer->SetListenerOrientation(forward, up);
    }
}

// From src/Audio/0x005B64C0_SoundManager_SetListenerOrientationFromQuat.cpp
// FUNCTION: 0x005B64C0
void SoundManager::SetListenerOrientationFromQuat(float *quat)
{
    Work w;

    w.v.x = 0.0f;
    w.v.y = 1.0f;
    w.v.z = 0.0f;
    Quaternion::RotateVector(&w.up, reinterpret_cast<const Quaternion *>(quat), &w.v);

    w.v.x = 0.0f;
    w.v.y = 0.0f;
    w.v.z = -1.0f;
    Quaternion::RotateVector(&w.fwd, reinterpret_cast<const Quaternion *>(quat), &w.v);

    SetListenerOrientation(&w.up.x, &w.fwd.x);
}

// FUNCTION: 0x005B6530
bool SoundEventInstance::ApplyEventProperties()
{
    EclipsePrivate::CContent *c = content;
    if (c != 0)
    {
        EventProperties *p = cachedProperties;
        if (p != 0)
        {
            is3D = p->is3D;
            maxDistance = p->maxDistance;
            return c->SetEventProperties(reinterpret_cast<const PropArgs *>(p));
        }
    }
    return false;
}

// From src/Audio/0x005B6560_SoundEventInstance_IsPlaying.cpp
// FUNCTION: 0x005B6560
bool SoundEventInstance::IsPlaying(bool arg)
{
    if (content != 0)
        return content->IsPlaying(arg);
    return false;
}

// From src/Audio/0x005B6580_SoundEventInstance_IsValid.cpp
// FUNCTION: 0x005B6580
bool SoundEventInstance::IsValid()
{
    if (content != 0)
        return content->IsValid();
    return false;
}

// FUNCTION: 0x005B65A0
unsigned char SoundEventInstance::FreeEvent()
{
    if (content)
        return content->FreeEvent();
    return 0;
}

// FUNCTION: 0x005B65C0
unsigned char SoundEventInstance::GetPlaybackPositionMs(unsigned long long *position)
{
    if (content == 0)
        return 0;
    return content->GetPlaybackPositionMs(position);
}

// FUNCTION: 0x005B65E0
bool SoundEventInstance::GetInfo(float *a, int *b, int *c)
{
    if (content == 0)
        return false;
    return content->GetInfo(a, b, c);
}

// From src/Audio/0x005B6600_SoundEventInstance_SetPlaybackPositionMs.cpp
// FUNCTION: 0x005B6600
unsigned char SoundEventInstance::SetPlaybackPositionMs(unsigned long long ms)
{
    if (content == 0)
        return 0;
    return content->SetPlaybackPositionMs(ms);
}

// FUNCTION: 0x005B6630
bool SoundEventInstance::ApplyVolumeAndPitch()
{
    if (content == 0)
        return false;
    return content->ApplyVolumeAndPitch();
}

// FUNCTION: 0x005B6650
bool SoundEventInstance::GetLengthMs(unsigned long long *a, bool b)
{
    if (content == 0)
        return false;
    return content->GetLengthMs(a, b);
}

// From src/Audio/0x005B6670_SoundEventInstance_Pause.cpp
// FUNCTION: 0x005B6670
bool SoundEventInstance::Pause()
{
    if (content != 0)
    {
        notWanted = 1;
        return content->Pause();
    }
    return false;
}

// From src/Audio/0x005B6690_SoundEventInstance_Resume.cpp
// FUNCTION: 0x005B6690
bool SoundEventInstance::Resume()
{
    if (content != 0)
    {
        notWanted = 0;
        return content->Resume();
    }
    return false;
}

// FUNCTION: 0x005B66B0
bool SoundEventInstance::SetParameter(void *name, float value, bool arg)
{
    if (content != 0)
        return content->SetParameter(name, value, arg);
    return false;
}

// FUNCTION: 0x005B66E0
int SoundEventInstance::GetParameterIndex(void *name)
{
    if (content != 0)
        return content->GetParameterIndex(name);
    return -1;
}

// From src/Audio/0x005B6700_SoundEventInstance_GetProperty.cpp
// FUNCTION: 0x005B6700
bool SoundEventInstance::GetProperty(ECBase::ECString *name, void *out)
{
    if (content != 0)
        return content->GetProperty(name, out);
    return false;
}

// FUNCTION: 0x005B6720
bool SoundEventInstance::GetParameterInfoByIndex(int index, void *info)
{
    if (content)
        return content->GetParameterInfoByIndex(index, static_cast<EclipsePrivate::ParamInfo *>(info));
    return false;
}

// From src/Audio/0x005B6740_SoundEventInstance_SetParameterByIndex.cpp
// FUNCTION: 0x005B6740
unsigned char SoundEventInstance::SetParameterByIndex(int index, const void *info)
{
    unsigned char r = 0;
    if (content != 0)
        r = content->SetParameterByIndex(index, info);
    return r;
}

// FUNCTION: 0x005B6760
bool SoundEventInstance::GetGroupName(void *out)
{
    if (content != 0)
        return content->GetGroupName(out);
    return false;
}

// From src/Audio/0x005B6780_SoundEventInstance_Set3DVelocity.cpp
// FUNCTION: 0x005B6780
void SoundEventInstance::Set3DVelocity(const Math::Vector4f *velocity)
{
    if (content)
        content->Set3DVelocity(&velocity->x);
}

// From src/Audio/0x005B67A0_SoundEventInstance_GetPosition.cpp
// FUNCTION: 0x005B67A0
Math::Vector4f *SoundEventInstance::GetPosition(Math::Vector4f *out)
{
    EclipsePrivate::CContent *c = content;
    if (c)
    {
        out->x = c->position.x;
        out->y = c->position.y;
        out->z = c->position.z;
        return out;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    return out;
}

// From src/Audio/0x005B67D0_SoundEventInstance_Set3DPosition.cpp
// FUNCTION: 0x005B67D0
void SoundEventInstance::Set3DPosition(const Math::Vector4f *position)
{
    if (content)
        content->Set3DPosition(&position->x);
}

// FUNCTION: 0x005B67F0
void SoundEventInstance::Set3DOrientation(const Math::Vector4f *forward)
{
    if (content)
        content->Set3DOrientation(&forward->x);
}

// From src/Audio/0x005B6810_SoundEventInstance_SetOrientationFromQuat.cpp
// FUNCTION: 0x005B6810
void SoundEventInstance::SetOrientationFromQuat(const float *quat_xyzw)
{
    if (content)
    {
        __declspec(align(16)) Vector3 out;
        __declspec(align(16)) Vector3 v;
        v.x = 0.0f;
        v.y = 1.0f;
        v.z = 0.0f;
        Quaternion::RotateVector(&out, reinterpret_cast<const Quaternion *>(quat_xyzw), &v);
        content->Set3DOrientation(&out.x);
    }
}

// From src/Audio/0x005B6860_SoundEventInstance_GetEventPath.cpp
// FUNCTION: 0x005B6860
bool SoundEventInstance::GetEventPath(ECBase::ECString *outName)
{
    if (content != 0)
    {
        *outName = content->eventPath;
        ECBase::ECString soundDef;
        int idx = -1;
        content->GetSoundDefIndex(&idx, soundDef);
        if (idx >= 0)
        {
            idx = (int)outName->find_last_of(L"/", 0xffffffff);
            if (idx > 0)
            {
                *outName = outName->Left(idx + 1) + soundDef;
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x005B6980
void SoundEventInstance::SetPitchOffset(float pitch)
{
    if (content != 0)
        content->SetPitchOffset(pitch);
}

// From src/Audio/0x005B69A0_SoundEventInstance_SetReverbPresetName.cpp
// FUNCTION: 0x005B69A0
void SoundEventInstance::SetReverbPresetName(const ECBase::ECString &name)
{
    reverbPreset = name;
    if (content != 0)
        content->SetReverbPresetName(name);
}

// From src/Audio/0x005B69D0_SoundEventInstance_ApplyReverbInstance.cpp
// FUNCTION: 0x005B69D0
bool SoundEventInstance::ApplyReverbInstance()
{
    if (content != 0)
        return content->ApplyReverbInstance();
    return false;
}

// FUNCTION: 0x005B69F0
void SoundEventInstance::GetOcclusion(float *a, float *b)
{
    if (content)
        content->GetOcclusion(a, b);
}

// FUNCTION: 0x005B6A10
void SoundEventInstance::SetOcclusion(float direct, float reverb)
{
    if (content != 0)
        content->SetOcclusion(direct, reverb);
}

// FUNCTION: 0x005B6A40
void *SoundEventInstance::GetEvent()
{
    if (content != 0)
        return reinterpret_cast<void *>(content->GetEvent());
    return 0;
}

// FUNCTION: 0x005B6A60
bool SoundEventInstance::GetEventProperties(void *out, bool fromEvent)
{
    if (content != 0)
    {
        if (!fromEvent && cachedProperties != 0)
        {
            *static_cast<EventProperties *>(out) = *cachedProperties;
            return true;
        }
        return content->GetEventProperties(static_cast<int *>(out), !fromEvent);
    }
    return false;
}

// FUNCTION: 0x005B6AB0
bool SoundEventInstance::SetEventProperties(void *block)
{
    if (block)
    {
        if (cachedProperties == 0)
            cachedProperties = new EventProperties;
        *cachedProperties = *static_cast<const EventProperties *>(block);
        return ApplyEventProperties();
    }
    return false;
}

// FUNCTION: 0x005B6AF0
bool SoundEventInstance::ApplyMaxDistanceScale()
{
    if (content != 0)
    {
        if (content->SetCustomRolloffMaxDistance(distanceScale * maxDistance))
            return true;
    }
    return false;
}

// From src/Audio/0x005B6B30_SoundEventInstance_GetCategoryName.cpp
// FUNCTION: 0x005B6B30
bool SoundEventInstance::GetCategoryName(ECBase::ECString &outName)
{
    if (content != 0)
    {
        content->GetCategoryName(outName);
        return true;
    }
    return false;
}

// From src/Audio/0x005B6B60_SoundManager_GetProjectEventNames.cpp
// FUNCTION: 0x005B6B60
bool SoundManager::GetProjectEventNames(const ECBase::ECString &project, ECBase::ECDynArray<ECBase::ECString> *names)
{
    if (renderer != 0)
    {
        return renderer->GetProjectEventNames(const_cast<ECBase::ECString *>(&project), names);
    }
    return false;
}

// From src/Audio/0x005B6B80_SoundManager_SetReverbPresets.cpp
// FUNCTION: 0x005B6B80
void SoundManager::SetReverbPresets(void *names)
{
    if (renderer)
    {
        renderer->SetReverbPresets(names);
    }
}

// From src/Audio/SoundManager.cpp
// FUNCTION: 0x005B6BA0
bool SoundManager::GetStringByRowId(int tableId, int rowId, int columnId, ECBase::ECString *out)
{
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table && rowId >= 0)
    {
        return table->GetStringByRowId(rowId, columnId, out);
    }
    return false;
}

// FUNCTION: 0x005B6BE0
MusicController::MusicController()
{
    lastMode = -1;
    volume = 1.0f;
    initialised = 0;
    optionsVolume = 1.0f;
    musicDisabled = 0;
    theme = 0;
    pendingStateDelay = -1.0f;
    oneShotTheme = 0;
    themePlayingSeen = 0;
    pendingState = 0.0f;
    endOfGameCredits = 0;
    creditsUseChargenTrack = 1;
    pendingTrack.delay = -1.0f;
}

// FUNCTION: 0x005B6CB0
bool MusicController::Initialize(bool musicDisabled)
{
    this->musicDisabled = musicDisabled;
    this->initialised = true;
    return true;
}

// FUNCTION: 0x005B6CD0
bool MusicController::SetIntensity(float state, float delay)
{
    this->pendingStateDelay = delay;
    this->pendingState = state;
    return false;
}

// From src/Audio/0x005B6CF0_MusicThemeWrapper_MusicThemeWrapper.cpp
// FUNCTION: 0x005B6CF0
MusicThemeWrapper::~MusicThemeWrapper()
{
    if (content != 0)
    {
        delete content;
        content = 0;
    }
}

// From src/Audio/0x005B6D10_MusicThemeWrapper_Restart.cpp
// FUNCTION: 0x005B6D10
void MusicThemeWrapper::Restart()
{
    if (content != 0)
        content->Restart();
}

// From src/Audio/0x005B6D20_MusicThemeWrapper_SetTheme.cpp
// FUNCTION: 0x005B6D20
bool MusicThemeWrapper::SetTheme(const ECBase::ECString &name, int delay)
{
    if (content != 0)
        return content->SetTheme(name, delay);
    return false;
}

// From src/Audio/0x005B6D40_MusicThemeWrapper_SetTrack.cpp
// FUNCTION: 0x005B6D40
bool MusicThemeWrapper::SetTrack(ECBase::ECString *track, bool flag, bool force)
{
    if (content != 0)
        return content->SetTrack(track, flag, force);
    return false;
}

// From src/Audio/0x005B6D60_MusicThemeWrapper_Update.cpp
// FUNCTION: 0x005B6D60
void MusicThemeWrapper::Update(float dt, bool mode)
{
    if (content != 0)
        content->Update(dt, mode);
}

// From src/Audio/0x005B6D80_MusicThemeWrapper_SetVolume.cpp
// FUNCTION: 0x005B6D80
void MusicThemeWrapper::SetVolume(float volume)
{
    if (content != 0)
        content->SetVolume(volume);
}

// From src/Audio/0x005B6DA0_MusicThemeWrapper_Stop.cpp
// FUNCTION: 0x005B6DA0
void MusicThemeWrapper::Stop(int arg)
{
    if (content != 0)
        content->Stop(arg);
}

// From src/Audio/0x005B6DB0_MusicThemeWrapper_GetReturnToMainOnEnd.cpp
// FUNCTION: 0x005B6DB0
bool MusicThemeWrapper::GetReturnToMainOnEnd()
{
    if (content != 0)
        return content->GetReturnToMainOnEnd();
    return false;
}

// From src/Audio/0x005B6DC0_MusicThemeWrapper_IsPlaying.cpp
// FUNCTION: 0x005B6DC0
bool MusicThemeWrapper::IsPlaying(bool needChannels)
{
    if (content != 0)
        return content->IsPlaying(needChannels);
    return false;
}

// From src/Audio/0x005B6DE0_MusicThemeWrapper_HasTrackEnded.cpp
// FUNCTION: 0x005B6DE0
bool MusicThemeWrapper::HasTrackEnded()
{
    if (content != 0)
        return content->HasTrackEnded();
    return false;
}

// From src/Audio/0x005B6DF0_MusicThemeWrapper_SetMusicState.cpp
// FUNCTION: 0x005B6DF0
bool MusicThemeWrapper::SetMusicState(float state)
{
    if (content != 0)
        return content->SetMusicState(state);
    return false;
}

// From src/Audio/0x005B6E10_MusicThemeWrapper_GetCurrentTrackName.cpp
// FUNCTION: 0x005B6E10
bool MusicThemeWrapper::GetCurrentTrackName(ECBase::ECString *outName)
{
    if (content != 0)
        return content->GetCurrentTrackName(outName);
    return false;
}

// FUNCTION: 0x005B6E30 std::pair<ECBase::ECString,ECBase::ECString>::pair<ECBase::ECString,ECBase::ECString>

// From src/Audio/0x005B6E80_SoundManager_SetMusicIntensity.cpp
// FUNCTION: 0x005B6E80
bool SoundManager::SetMusicIntensity(float state, float delay)
{
    if (music != 0)
    {
        return music->SetIntensity(state, delay);
    }
    return false;
}

// FUNCTION: 0x005B6EB0
void SoundEventInstance::SmoothOcclusion(float dt)
{
    float fVar1;
    float reverb;

    if (occlusionDirectWanted == occlusionDirectApplied)
    {
        return;
    }
    if (dt > 0.0f)
    {
        if (occlusionDirectApplied > occlusionDirectWanted)
        {
            fVar1 = occlusionDirectApplied - dt * 1.2000000476837158;
            occlusionDirectApplied = fVar1;
            if (!(fVar1 < occlusionDirectWanted))
                goto LAB_005b6f33;
        }
        else
        {
            fVar1 = dt * 1.2000000476837158 + occlusionDirectApplied;
            occlusionDirectApplied = fVar1;
            if (!(occlusionDirectWanted < fVar1))
                goto LAB_005b6f33;
        }
    }
    occlusionDirectApplied = occlusionDirectWanted;
LAB_005b6f33:
    reverb = occlusionReverbWanted;
    occlusionReverbApplied = reverb;
    SetOcclusion(occlusionDirectApplied, reverb);
}

// From src/Audio/0x005B6F60_SoundManager_GetMaterialLabelHash.cpp
// FUNCTION: 0x005B6F60
unsigned int SoundManager::GetMaterialLabelHash(int tableId, int row)
{
    ECBase::ECString name;
    GetStringByRowId(tableId, row, 0xb49ca166, &name);
    if (name.size() == 0)
    {
        name = ECBase::ECString("Unknown");
    }
    return ((ECBase::ECString &)name.Trim(L" \t")).ToLowerAscii().Crc32();
}

// FUNCTION: 0x005B7070
void MusicController::RestartTheme()
{
    if (this->theme != 0)
    {
        this->theme->Restart();
    }
}

// From src/Audio/0x005B7080_MusicController_StopTheme.cpp
// FUNCTION: 0x005B7080
void MusicController::StopTheme(int arg)
{
    if (this->initialised && this->theme)
    {
        this->theme->Stop(arg);
    }
}

// From src/Audio/0x005B70A0_MusicController_IsThemePlaying.cpp
// FUNCTION: 0x005B70A0
bool MusicController::IsThemePlaying()
{
    if (this->initialised && this->theme != 0)
    {
        return this->theme->IsPlaying(true);
    }
    return false;
}

// FUNCTION: 0x005B70C0
bool MusicController::PlayTrack(void *trackInfo)
{
    SoundEventInstance::MusicTrack *info = static_cast<SoundEventInstance::MusicTrack *>(trackInfo);
    if (this->theme != 0)
    {
        if (info->delay <= 0.0f)
        {
            return this->theme->SetTrack(&info->name, *reinterpret_cast<const bool *>(&info->returnToMain), false);
        }
        this->pendingTrack.name = info->name;
        this->pendingTrack.delay = info->delay;
        this->pendingTrack.returnToMain = *reinterpret_cast<const bool *>(&info->returnToMain);
        return true;
    }
    return false;
}

// FUNCTION: 0x005B7110
bool MusicController::SetTrack(void *track, bool flag, bool force)
{
    if (this->theme != 0)
    {
        return this->theme->SetTrack((ECBase::ECString *)(track), flag, force);
    }
    return false;
}

// From src/Audio/0x005B7130_MusicController_SetVolume.cpp
// FUNCTION: 0x005B7130
void MusicController::SetVolume(float volume)
{
    this->volume = volume;
    if (this->theme != 0)
    {
        this->theme->SetVolume(volume * this->optionsVolume);
    }
}

typedef std::pair<ECBase::ECString, ECBase::ECString> ProjectPair;

// SyncProjects uses the same array element and default at 0x00C324BC.
// FUNCTION: 0x005B7170
template <> void *ECBase::ECDynArray<ProjectPair>::At(unsigned int index)
{
    return GetOrDefault(index);
}

// FUNCTION: 0x005B7220
void SoundManager::TestOcclusion(SoundEventInstance *instance, bool atStart)
{
    static int s_testPercent = 100;
    Math::Vector4f a;
    __declspec(align(16)) Vector3 c;
    float dist;
    float occ;
    float info;

    if (occlusionEnabled == 0)
        return;
    if (instance->occludable == 0)
        return;
    if (gameMode == 0xc)
        return;
    if (instance->is3D != 1)
        return;
    if (atStart)
    {
        instance->GetPosition(&a);
        if (instance->headRelative & 1)
        {
            dist = Vector3::Magnitude(reinterpret_cast<const Vector3 &>(a));
        }
        else
        {
            __m128 listenerV;
            {
                Math::Vector4f listener;
                GetListenerPosition(&listener);
                listenerV = listener.v;
            }
            {
                Math::Vector4f diff;
                diff.v = _mm_sub_ps(a.v, listenerV);
                dist = Vector3::Magnitude(reinterpret_cast<const Vector3 &>(diff));
            }
        }

        if (dist > instance->maxDistance * 1.25)
            return;
    }
    instance->GetOcclusion(&occ, &dist);
    if (instance->GetInfo(&info, 0, 0))
    {
        if (!(info > 0.0f) && occ != 1.0f && !atStart)
        {
            instance->occlusionSnap = 1;
            return;
        }
        EclipsePrivate::CContentRenderer *r = renderer;
        Math::Vector4f *p = &r->listenerPosition;
        a.x = p->x;
        a.y = p->y;
        a.z = p->z;
        Math::Vector4f b;
        instance->GetPosition(&b);
        __m128 right = a.v;
        _ReadWriteBarrier();
        __m128 left = b.v;
        _ReadWriteBarrier();
        _mm_store_ps(&c.x, _mm_sub_ps(left, right));
        if (Vector3::Magnitude(c) > 0.05f)
        {
            if (rand() % 100 > s_testPercent)
                return;
            occlusionCache.Query(&b.x, &a.x, &occ, (int *)&dist);
        }
        else
        {
            occ = 0.0f;
            dist = 0.0f;
        }
        instance->occlusionDirectWanted = occ;
        instance->occlusionReverbWanted = dist;
        if (instance->occlusionSnap != 0)
        {
            instance->SmoothOcclusion(-1.0f);
            instance->occlusionSnap = 0;
        }
    }
}

// FUNCTION: 0x005B73F0
void MusicController::ReturnToMainIfFlagged()
{
    if (this->theme != 0)
    {
        if (this->theme->GetReturnToMainOnEnd())
        {
            this->SetTrack(TrackArgument(L"main"), false, true);
        }
    }
}

// FUNCTION: 0x005B7470
void MusicController::ResetTheme()
{
    MusicThemeWrapper *t = this->theme;
    if (t != 0)
    {
        t->~MusicThemeWrapper();
        ::operator delete(t);
        this->theme = 0;
    }
    this->pendingStateDelay = -1.0f;
    this->pendingState = 0.0f;
    this->themeName.Assign(L"");
    this->returnTheme.Assign(L"");
    this->lastMode = -1;
    this->oneShotTheme = 0;
}

// FUNCTION: 0x005B74E0 ECBase::ECDynArray<int>::At

// From src/Audio/0x005B7540_SoundManager_SetCategoryPaused.cpp
// FUNCTION: 0x005B7540
bool SoundManager::SetCategoryPaused(const ECBase::ECString &categoryName, bool paused)
{
    bool result;
    if (renderer)
    {
        ECBase::ECString &name = const_cast<ECBase::ECString &>(categoryName);
        int voice = name.Find(L"VO", 0);
        bool ambient = name == L"ambient";
        if (!ambient)
        {
            ambient = name == L"vfxamb_combat";
        }
        if (ambient || voice == 0)
        {
            unsigned count = liveInstances.size();
            for (unsigned i = 0; i < count; ++i)
            {
                SoundEventInstance *instance = liveInstances[i];
                if (instance)
                {
                    ECBase::ECString category;
                    instance->GetCategoryName(category);
                    if (category == name)
                    {
                        if (paused)
                        {
                            instance->Pause();
                        }
                        else
                        {
                            instance->Resume();
                        }
                    }
                }
            }
        }
        result = renderer->SetCategoryPaused(categoryName, paused);
    }
    else
    {
        result = false;
    }
    return result;
}

// FUNCTION: 0x005B76B0
void SoundEmitter::SetReverbPresetName(const ECBase::ECString &name)
{
    unsigned count = instances.size();
    for (unsigned i = 0; i < count; ++i)
        instances[i]->SetReverbPresetName(name);
    reverbPreset = name;
}

// FUNCTION: 0x005B7710
void SoundEmitter::FlushTransformToInstances()
{
    unsigned count = instances.size();
    for (unsigned i = 0; i < count; ++i)
    {
        SoundEventInstance *instance = instances[i];
        if (instance && dirty)
        {
            instance->Set3DPosition(&position);
            instance->Set3DOrientation(&direction);
            instance->Set3DVelocity(&velocity);
        }
    }
    dirty = 0;
}

// From src/Audio/0x005B7790_SoundManager_SetReverbPreset.cpp
// FUNCTION: 0x005B7790
bool SoundManager::SetReverbPreset(const ECBase::ECString &name, float unused, float time)
{
    if (renderer != 0)
    {
        bool ok = renderer->SetReverb((void *)&name, unused, time);
        if (ok)
        {
            const ECBase::ECDynArray<SoundEventInstance *> &instances = liveInstances;
            unsigned int count = instances.size();
            for (unsigned int i = 0; i < count; ++i)
            {
                SoundEventInstance *instance = instances[i];
                if (instance != 0)
                    instance->ApplyReverbInstance();
            }
            listenerReverbPreset = name;
        }
        return ok;
    }
    return false;
}

// FUNCTION: 0x005B7850
MusicController::~MusicController()
{
    ResetTheme();
}

// FUNCTION: 0x005B78D0 WStringMap<CategoryDuckingEvent *>::GetFoundValue

// From src/Audio/0x005B7AC0_SoundManager_UnregisterInstance.cpp
// FUNCTION: 0x005B7AC0
void SoundManager::UnregisterInstance(SoundEventInstance *instance)
{
    liveInstances.RemoveValue(instance);

    unsigned emitterIndex = 0;
    unsigned emitterCount;
    if (!emitters.RawFirst())
    {
        static_cast<volatile unsigned &>(emitterCount) = 0;
    }
    else
    {
        static_cast<volatile unsigned &>(emitterCount) = emitters.RawLast() - emitters.RawFirst();
    }

    if (emitterCount > 0)
    {
        do
        {
            SoundEmitter *emitter = ElementOrDefault(emitters, emitterIndex);
            _ReadWriteBarrier();
            ECBase::ECDynArray<SoundEventInstance *> *instances = &emitter->instances;
            _ReadWriteBarrier();
            unsigned instanceCount = instances->InlineSize();
            unsigned instanceIndex = 0;
            if (instanceCount > 0)
            {
                do
                {
                    SoundEventInstance *item = CheckedElementOrZero(*instances, instanceIndex);
                    if (item == instance)
                    {
                        SoundEventInstance *value = item;
                        instances->RemoveValue(value);
                    }
                    ++instanceIndex;
                } while (instanceIndex < instanceCount);
            }
            ++emitterIndex;
        } while (emitterIndex < emitterCount);
    }
}

// FUNCTION: 0x005B7BC0
template <> void WStringMap<EclipsePrivate::CContentBank *>::ClearAndDeleteValues()
{
    Map &entries = map;
    for (Map::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}

// From src/Audio/0x005B80B0_SoundManager_GetProjectGroupProperty.cpp
// FUNCTION: 0x005B8060
template <class T> T WStringMap<T>::FindValue(const ECBase::ECString &key)
{
    FindResult r = Find(key);
    if (!r.found)
    {
        return 0;
    }
    return r.it->second;
}

// FUNCTION: 0x005B80B0
bool SoundManager::GetProjectGroupProperty(const ECBase::ECString &project, ECBase::ECString *group,
                                           ECBase::ECString *property, int *out)
{
    WStringMap<EclipsePrivate::CContentBank *>::FindResult r = projects->map.Find(project);
    if (r.found)
    {
        EclipsePrivate::CContentBank *bank = r.it->second;
        if (bank != 0)
        {
            return bank->GetGroupProperty(group, property, out);
        }
    }
    return false;
}

// FUNCTION: 0x005B8120
static void __fastcall ClearAndDeleteSoundProjectsInner(WStringMap<EclipsePrivate::CContentBank *> *projects)
{
    projects->ClearAndDeleteValues();
}

// From src/Audio/0x005B8630_SoundManager_UnloadProject.cpp
// FUNCTION: 0x005B8130
template <> void Map<int, ECBase::ECDynArray<int> *>::Erase(Iterator &i)
{
    if (i.valid)
    {
        entries.erase(i.it);
        i.valid = false;
    }
}

// FUNCTION: 0x005B81E0 ECBase::ECDynArray<std::pair<ECBase::ECString,ECBase::ECString> >::RemoveAt

// FUNCTION: 0x005B82A0
unsigned char SoundProjectMap::UnloadProject(void *name, unsigned char force)
{
    ECBase::ECString *n = (ECBase::ECString *)name;
    WStringMap<EclipsePrivate::CContentBank *>::FindResult r = map.Find(*n);
    if (r.found)
    {
        SoundProject *p = r.it->second;
        if (p->users == 1 || force)
        {
            map.map.erase(r.it);
            delete p;
        }
        else
        {
            p->users -= 1;
        }
        return 1;
    }
    return 0;
}

// FUNCTION: 0x005B8330
static void __fastcall ClearAndDeleteSoundProjects(WStringMap<EclipsePrivate::CContentBank *> *projects)
{
    ClearAndDeleteSoundProjectsInner(projects);
}

// FUNCTION: 0x005B8630
unsigned char SoundManager::UnloadProject(void *name, unsigned char force)
{
    unsigned char r = 0;
    if (projects != 0)
    {
        r = projects->UnloadProject(name, force);
    }
    return r;
}

// Emitted by SoundProjectMap's constructor at 0x005B8B40.
// FUNCTION: 0x005B8710 WStringMap<EclipsePrivate::CContentBank *>::WStringMap

// From src/Audio/0x005B8890_SoundManager_PickRandomSoundSetEntry.cpp
// FUNCTION: 0x005B8890
int SoundManager::PickRandomSoundSetEntry(const ECBase::ECString &project, int set)
{
    if (projects == 0)
    {
        return -1;
    }
    EclipsePrivate::CContentBank *bank = projects->map.FindValue(project);
    if (bank == 0)
    {
        return -1;
    }
    Map<int, ECBase::ECDynArray<int> *>::Iterator it = bank->soundSets.TryFind(set);
    if (!it.valid)
    {
        return -1;
    }
    ECBase::ECDynArray<int> *entries = bank->soundSets.ValueOrDefault(it);
    unsigned int count = entries->Count();
    if (count != 0)
    {
        unsigned int index = (unsigned int)rand() % count;
        int entry = *(int *)entries->At(index);
        entries->RemoveAt(index);
        bank->lastPlayed.entries[set] = entry;
        return entry;
    }
    bank->soundSets.Erase(it);
    delete entries;
    return -1;
}

// From src/Audio/0x005B8970_SoundManager_AddSoundSetEntries.cpp
// FUNCTION: 0x005B8970
unsigned char SoundManager::AddSoundSetEntries(const ECBase::ECString &project, int set,
                                               ECBase::ECDynArray<int> *entries)
{
    if (projects == 0)
    {
        return 0;
    }
    EclipsePrivate::CContentBank *bank = projects->map.FindValue(project);
    if (bank == 0)
    {
        return 0;
    }
    {
        Map<int, ECBase::ECDynArray<int> *>::Iterator found = bank->soundSets.TryFind(set);
        if (found.valid)
        {
            return 0;
        }
    }
    ECBase::ECDynArray<int> *list = new ECBase::ECDynArray<int>(0);
    int last = -1;
    bank->soundSets.entries[set] = list;
    {
        Map<int, int>::Iterator found = bank->lastPlayed.TryFind(set);
        if (found.valid)
        {
            last = bank->lastPlayed.ValueOrDefault(found);
        }
    }
    for (unsigned int i = 0; i < entries->size(); i++)
    {
        const int entry = (*entries)[i];
        if (entry != last)
        {
            list->push_back(entry);
        }
    }
    return 1;
}

// FUNCTION: 0x005B8AA0
SoundEmitter::SoundEmitter() : position(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), velocity(0.0f, 0.0f, 0.0f)
{
    registered = 0;
    dirty = 1;
    Math::Vector4f down(0.0f, -1.0f, 0.0f);
    direction.v = down.v;
}

// From src/Audio/0x005B8B40_SoundProjectMap_SoundProjectMap.cpp
// FUNCTION: 0x005B8B40
SoundProjectMap::SoundProjectMap() : map(0)
{
}

// From src/Audio/0x005B8B50_SoundProjectMap_SoundProjectMap.cpp
// FUNCTION: 0x005B8B50
SoundProjectMap::~SoundProjectMap()
{
    ClearAndDeleteSoundProjects(&map);
}

// FUNCTION: 0x005B8BB0
void SoundManager::AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column,
                                       ECBase::ECDynArray<ECBase::ECString> *paths)
{
    ECBase::ECString s;
    if (GetStringByRowId(table, row, column, &s) == 1)
    {
        paths->FindOrAppend(s);
    }
}

// FUNCTION: 0x005B8C60
bool SoundManager::LookupSoundEventPaths(unsigned int, std::vector<ECBase::ECString> *paths, const unsigned int *key)
{
    ECBase::ECDynArray<ECBase::ECString> *output = static_cast<ECBase::ECDynArray<ECBase::ECString> *>(paths);
    ECBase::ECString path;
    switch (key[0])
    {
    case 1: {
        AppendTableCellPath(0x94, key[2], key[1], output);
        unsigned int materialHash = GetMaterialLabelHash(0x99, key[3]);
        AppendTableCellPath(0x93, key[2], materialHash, output);
        break;
    }
    case 2:
        AppendTableCellPath(0x97, key[2], key[1], output);
        break;
    case 3:
        AppendTableCellPath(0x92, key[2], key[1], output);
        break;
    case 4: {
        unsigned int materialHash = GetMaterialLabelHash(0x99, key[2]);
        AppendTableCellPath(key[1], key[3], materialHash, output);
        break;
    }
    case 5:
        if (key[3] & 1)
        {
            if (GetStringByRowId(0x95, key[1], 0xB4498545, &path))
                output->FindOrAppend(path);
        }
        else
        {
            if (GetStringByRowId(0x96, key[1], key[2], &path))
                output->FindOrAppend(path);
        }
        break;
    }
    return true;
}

// FUNCTION: 0x005B8DF0
SoundManager::SoundManager()
    : listenerPosition(0.0f, 0.0f, 0.0f), settings(ducking, s_stealthDuckingDecibels), soundOff(false), voiceOff(false),
      musicOff(false), soundSlider(10.0f), voiceSlider(10.0f), musicSlider(10.0f), tableProjects(0), liveInstances(0),
      maxPlaybackGroups(0), emitters(0), categoryDuckingEvents(0)
{
    Math::Vector4f position;
    position.x = 0.0f;
    renderer = 0;
    position.y = 0.0f;
    projects = 0;
    position.z = 0.0f;
    music = 0;
    gameMode = -1;
    initialised = false;
    occlusionEnabled = true;
    allowMusicProjectLoad = false;
    ambientVoicesPlaying = 0;
    listenerPosition.v = position.v;
}

// FUNCTION: 0x005B8F70
SoundManager::~SoundManager()
{
}

// FUNCTION: 0x005B9020
SoundManager *SoundManager::Get()
{
    if (s_instance == 0)
    {
        s_instance = new SoundManager();
    }
    return s_instance;
}

// FUNCTION: 0x005B90A0
void SoundEventInstance::CreateContent()
{
    if (SoundManager::Get()->renderer != 0)
    {
        content = static_cast<EclipsePrivate::CContent *>(SoundManager::Get()->renderer->CreateContent());
        return;
    }
    content = 0;
}

// FUNCTION: 0x005B90E0
unsigned char SoundEventInstance::UpdateDucks(float dt)
{
    unsigned char result = 1;
    unsigned count = ducks.size();
    for (unsigned i = 0; i < count; ++i)
    {
        SoundDuck *d = ducks[i];
        if (d != 0)
        {
            d->Update(dt);
            if (!SoundManager::Get()->SetCategory(d, &d->gainNow, 0, &d->pitchNow))
                result = 0;
        }
    }
    return result;
}

// FUNCTION: 0x005B9170
void SoundEventInstance::OnStart()
{
    unsigned n = ducks.size();
    for (unsigned i = 0; i < n; ++i)
        ducks[i]->OnStart();
    unsigned m = pauseCategories.size();
    for (unsigned j = 0; j < m; ++j)
        SoundManager::Get()->SetCategoryPaused(pauseCategories[j], true);
}

// FUNCTION: 0x005B9250
void SoundEventInstance::OnStop()
{
    unsigned n = ducks.size();
    for (unsigned i = 0; i < n; ++i)
        ducks[i]->OnStop();
    unsigned m = pauseCategories.size();
    for (unsigned j = 0; j < m; ++j)
        SoundManager::Get()->SetCategoryPaused(pauseCategories[j], false);
    pauseCategories.Clear(false);
}

static __forceinline WStringMap<CategoryDuckingEvent *>::FindResult CopyCategoryFindResult(
    const WStringMap<CategoryDuckingEvent *>::FindResult &found)
{
    const WStringMap<CategoryDuckingEvent *>::Map::iterator position = found.it;
    _ReadWriteBarrier();
    return WStringMap<CategoryDuckingEvent *>::FindResult(position, found.found);
}

// FUNCTION: 0x005B9330
bool SoundEventInstance::Stop(bool immediate)
{
    if (content != 0)
    {
        if (ownedByManager != 0)
        {
            timeSinceStart = 9999.0f;
            timeAudible = 9999.0f;
        }
        OnStop();
        typedef WStringMap<CategoryDuckingEvent *> CategoryMap;
        ECBase::ECString category;
        GetCategoryName(category);
        if (category.size() != 0)
        {
            CategoryMap::FindResult entry =
                CopyCategoryFindResult(SoundManager::Get()->categoryDuckingEvents.Find(category));
            if (entry.found)
            {
                CategoryDuckingEvent *event = SoundManager::Get()->categoryDuckingEvents.GetFoundValue(entry);
                event->count -= 1;
            }
        }
        notWanted = 1;
        return content->Stop(immediate);
    }
    return false;
}

// FUNCTION: 0x005B9450
void SoundEventInstance::SetVolume(float db)
{
    if (content)
        content->SetVolume(SoundManager::Get()->DecibelsToGain(db));
}

// FUNCTION: 0x005B9490
SoundEmitter::~SoundEmitter()
{
    instances.Clear(true);
    if (registered != 0)
    {
        SoundEmitter *self = this;
        SoundManager *mgr = SoundManager::Get();
        mgr->emitters.RemoveValue(self);
    }
}

// FUNCTION: 0x005B9520
void SoundEmitter::AttachInstance(SoundEventInstance *instance)
{
    if (instance != 0)
    {
        SoundEventInstance *inst = instance;
        if (instances.IndexOf(instance) == -1)
        {
            instances.push_back(instance);
        }
        inst->Set3DPosition(&position);
        inst->Set3DOrientation(&direction);
        inst->Set3DVelocity(&velocity);
        SoundManager *mgr = SoundManager::Get();
        if (mgr != 0 && registered == 0)
        {
            // the exe reuses the argument's slot for this emitter's address
            SoundEmitter *&self = reinterpret_cast<SoundEmitter *&>(instance);
            self = this;
            ECBase::ECDynArray<SoundEmitter *> *emitters = &SoundManager::Get()->emitters;
            if (emitters->IndexOf(self) == -1)
            {
                emitters->push_back(self);
            }
            registered = 1;
        }
    }
}

// FUNCTION: 0x005B95C0
void SoundEmitter::StopAllInstances()
{
    unsigned count = instances.size();
    for (unsigned i = 0; i < count; ++i)
    {
        SoundEventInstance *instance = instances[i];
        if (instance)
        {
            instance->Stop(0);
        }
    }
    dirty = 0;
}

// From src/Audio/0x005B9620_SoundProjectMap_LoadProject.cpp
// FUNCTION: 0x005B9620
unsigned char SoundProjectMap::LoadProject(void *name, unsigned char precache)
{
    ECBase::ECString *n = (ECBase::ECString *)name;
    if (n->size() == 0)
    {
        return 0;
    }
    if (n->operator==(L"music"))
    {
        if (SoundManager::Get()->allowMusicProjectLoad == 0)
        {
            return 0;
        }
    }
    WStringMap<EclipsePrivate::CContentBank *>::FindResult r = map.Find(*n);
    if (r.found != 0)
    {
        r.it->second->users += 1;
        return 1;
    }
    SoundProject *p = SoundManager::Get()->renderer->CreateContentBank();
    if (p == 0)
    {
        return 0;
    }
    p->name = *n;
    if (!p->Load())
    {
        delete p;
        return 0;
    }
    map.map[*n] = p;
    if (precache != 0)
    {
        if (!p->Precache(true))
        {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: 0x005B9710
MusicThemeWrapper::MusicThemeWrapper()
{
    content = 0;
    if (SoundManager::Get()->renderer != 0)
    {
        content = SoundManager::Get()->renderer->CreateMusicThemeContent();
    }
}

static __forceinline void StripSpaces(ECBase::ECString &value, const ECBase::ECString &from, const ECBase::ECString &to)
{
    value.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

static __forceinline bool Different(ECBase::ECString &left, const ECBase::ECString &right)
{
    return left.operator!=(const_cast<ECBase::ECString *>(&right));
}

static __forceinline void ParseDuckParameters(SoundEventInstance &instance, SoundDuck *ptr, ECBase::ECString &name,
                                              const ECBase::ECString &duckPrefix)
{
    SoundDuck &duck = *ptr;
    ECBase::ECString rest = name.Right(name.GetLength() - duckPrefix.GetLength());
    unsigned comma = rest.Find(L",", 0);
    duck.category = rest.Left(comma);
    StripSpaces(duck.category, L" ", L"");
    ECBase::ECString values = rest.Right(rest.GetLength() - comma - 1);
    duck.attack = values.WideToFloat() * 0.0010000000474974513;
    int next = values.Find(L",", 0);
    values = values.Right(values.GetLength() - next - 1);
    duck.hold = values.WideToFloat() * 0.0010000000474974513;
    next = values.Find(L",", 0);
    values = values.Right(values.GetLength() - next - 1);
    duck.release = values.WideToFloat() * 0.0010000000474974513;
    next = values.Find(L",", 0);
    values = values.Right(values.GetLength() - next - 1);
    duck.gain = SoundManager::Get()->DecibelsToGain(values.WideToFloat());
    next = values.Find(L",", 0);
    if (next >= 0)
    {
        values = values.Right(values.GetLength() - next - 1);
        duck.pitch = values.WideToFloat();
    }
    if (duck.release < 0.0 || duck.hold < 0.0 || duck.attack < 0.0 || duck.gain > 1 || duck.gain < 0)
    {
        ECBase::ECString path;
        instance.GetEventPath(&path);
        delete &duck;
    }
    else
        instance.ducks.push_back(ptr);
}

// FUNCTION: 0x005B9750
bool SoundEventInstance::ParseEventParameters()
{
    EclipsePrivate::ParamInfo info;
    int index = 0;
    ducks.Clear(false);
    if (GetParameterInfoByIndex(index, &info))
        do
        {
            ++index;
            ECBase::ECString name(info.name);
            ECBase::ECString duckPrefix(L"#duck:");
            if ((int)name.find(duckPrefix, 0) >= 0)
            {
                ParseDuckParameters(*this, new SoundDuck, name, duckPrefix);
            }
            ECBase::ECString pausePrefix(L"#pause:");
            if ((int)name.find(pausePrefix, 0) >= 0)
            {
                ECBase::ECString pause = name.Right(name.GetLength() - pausePrefix.GetLength());
                StripSpaces(pause, L" ", L"");
                int comma = pause.Find(L",", 0);
                if (comma > 0)
                    pause = pause.Left(comma);
                if (pauseCategories.IndexOf(pause) == -1)
                    pauseCategories.push_back(pause);
            }
            ECBase::ECString musicPrefix(L"#music:");
            if ((int)name.find(musicPrefix, 0) >= 0)
            {
                ECBase::ECString music = name.Right(name.GetLength() - musicPrefix.GetLength());
                int comma = music.Find(L",", 0);
                StripSpaces(music, L" ", L"");
                musicTrack.name = music.Left(comma);
                musicTrack.returnToMain = 0;
                comma = music.Find(L",", 0);
                if (comma >= 0)
                {
                    music = music.Right(music.GetLength() - comma - 1);
                    if (music.WideToLongSigned() > 0 && Different(musicTrack.name, "combat") &&
                        Different(musicTrack.name, "main"))
                        musicTrack.returnToMain = 1;
                }
                comma = music.Find(L",", 0);
                if (comma >= 0)
                {
                    music = music.Right(music.GetLength() - comma - 1);
                    musicTrack.delay = music.WideToFloat() * 0.0010000000474974513;
                }
            }
        } while (GetParameterInfoByIndex(index, &info));
    return true;
}

// FUNCTION: 0x005BA090
void SoundManager::StopAllEmitters()
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i)
    {
        SoundEmitter *e = emitters[i];
        if (e)
            e->StopAllInstances();
    }
}

// From src/Audio/0x005BA100_SoundManager_StopByPath.cpp
// FUNCTION: 0x005BA100
void SoundManager::StopByPath(ECBase::ECString *path)
{
    unsigned int count = liveInstances.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ECBase::ECString name;
        liveInstances[i]->GetEventPath(&name);
        if (name == *path)
        {
            liveInstances[i]->Stop(false);
        }
    }
}

// From src/Audio/SoundManager_2.cpp
// FUNCTION: 0x005BA220
unsigned char SoundManager::LoadProject(void *name, unsigned char precache)
{
    SoundProjectMap *p = projects;
    unsigned char result = false;
    if (p)
    {
        result = p->LoadProject(name, precache);
    }
    return result;
}

// FUNCTION: 0x005BA240
SoundEventInstance::SoundEventInstance()
    : timeSinceStart(-1.0f), timeAudible(-1.0f), projectName(), reverbPreset(), content(0), ducks(0),
      pauseCategories(0), musicTrack()
{
    maxDistance = listenerDistance = -1.0f;
    ownedByManager = 0;
    holdsProject = 0;
    occlusionDirectWanted = 0.0f;
    occludable = 1;
    occlusionReverbWanted = 0.0f;
    useMaxPlaybacksFix = 0;
    occlusionDirectApplied = 0.0f;
    notWanted = 1;
    occlusionReverbApplied = 0.0f;
    maxPlaybacks = 0;
    is3D = 0;
    distanceScale = 1.0f;
    headRelative = 0;
    timeParamIndex = -1;
    lengthMs = 0;
    cachedProperties = 0;
    occlusionSnap = 1;
    CreateContent();
}

// FUNCTION: 0x005BA350
SoundEventInstance::~SoundEventInstance()
{
    ducks.DeleteAll(false);
    Stop(false);
    if (useMaxPlaybacksFix != 0)
    {
        ECBase::ECString path;
        GetEventPath(&path);
        typedef WStringMap<ECBase::ECDynArray<SoundEventInstance *> *> GroupMap;
        GroupMap::FindResult r = SoundManager::Get()->maxPlaybackGroups.Find(path);
        if (r.found)
        {
            SoundManager::Get();
            ECBase::ECDynArray<SoundEventInstance *> *group = r.it->second;
            if (group != 0)
            {
                group->RemoveValue(this);
                // the null start tested, then the count (IsEmpty's body, inline)
                if (!(group->RawFirstRef() &&
                      static_cast<unsigned int>(group->RawLastRef() - group->RawFirstRef()) > 0))
                {
                    SoundManager::Get()->maxPlaybackGroups.Erase(&r);
                    delete group;
                }
            }
        }
    }
    SoundManager::Get()->UnregisterInstance(this);
    if (cachedProperties != 0)
    {
        ::operator delete(cachedProperties);
        cachedProperties = 0;
    }
    if (content != 0)
    {
        delete content;
        content = 0;
    }
    if (holdsProject != 0)
        SoundManager::Get()->UnloadProject(&projectName, 0);
}

static __forceinline SoundManager::SoundSettings GetSoundSettings(SoundManager *manager)
{
    return manager->settings;
}

static __forceinline const wchar_t *VoiceWStr(const ECBase::ECString &s)
{
    return s.c_str();
}

static __forceinline const char *VoiceCStr(const ECBase::PoolCharString &s)
{
    return s.c_str();
}

// Instantiate vector<pair<ECString, ECString>>::_Insert_n before the
// inline_depth pragma so ~pair stays out of line (matching 0x00BAE31C).
template void std::vector<std::pair<ECBase::ECString, ECBase::ECString> >::_Insert_n(
    std::vector<std::pair<ECBase::ECString, ECBase::ECString> >::iterator,
    std::vector<std::pair<ECBase::ECString, ECBase::ECString> >::size_type,
    const std::pair<ECBase::ECString, ECBase::ECString> &);

#pragma inline_depth(0)
static __forceinline void ResolveVoiceFallback(SoundEventInstance *self, ECBase::ECString *name, bool mode,
                                               bool &resolved)
{
    ECBase::ECString prefix;
    ECBase::ECString suffix;
    int pos = (int)name->find_last_of(L"/", (ECBase::ECString::size_type)-1);
    if (pos >= 0)
    {
        prefix = name->Left(pos + 1).ToLowerAscii();
        suffix = name->CheckedSubstring(pos + 1, (unsigned)-1);
    }
    if (prefix.Find(L"/vo/", 0) > 0)
    {
        ECBase::ECString path;
        for (int i = 0; i < 4; i++)
        {
            const wchar_t *p = VoiceWStr(prefix);
            ECBase::ECString::Format(&path, L"%s%s", p, g_voiceCategoryNames[i]);
            if (self->content->LoadEvent(&path, mode, true))
            {
                const char *lines;
                int index = -1;
                if (self->GetProperty(&g_allLinesListName, &lines))
                {
                    ECBase::PoolCharString lineName = suffix.ToNarrow();
                    const char *target = VoiceCStr(lineName);
                    char token[16];
                    const char *cursor = lines;
                    int n = 0;
                    char c;
                    // The property is a semicolon-separated list of voice line names.
                    do
                    {
                        c = *cursor;
                        if (c == 0 || c == ';')
                        {
                            token[n] = 0;
                            ++index;
                            if (strcmp(token, target) == 0)
                            {
                                SoundManager::Get()->StopByPath(name);
                                self->content->SetSoundDefIndex(index, suffix);
                                resolved = true;
                                goto voiceDone;
                            }
                            n = 0;
                        }
                        else
                        {
                            token[n++] = c;
                            if (n > static_cast<int>(sizeof(token)) - 1)
                                n = sizeof(token) - 1;
                        }
                        ++cursor;
                    } while (c);
                }
            }
        }
    voiceDone:;
    }
}
#pragma inline_depth()

static __forceinline void LoadResolvedEvent(SoundEventInstance *self, ECBase::ECString *name, bool mode, bool &resolved)
{
    resolved = self->content->LoadEvent(name, mode, false);
    if (!resolved)
    {
        ResolveVoiceFallback(self, name, mode, resolved);
    }
}

static __forceinline void ApplyPlaybackLimit(SoundEventInstance *self, ECBase::ECString *name, bool hasProperties,
                                             EventProperties &props)
{
    if (!self->useMaxPlaybacksFix)
        return;

    typedef ECBase::ECDynArray<SoundEventInstance *> InstanceList;
    typedef WStringMap<InstanceList *> GroupMap;
    GroupMap::FindResult found = SoundManager::Get()->maxPlaybackGroups.Find(*name);
    if (found.found)
    {
        InstanceList *list = SoundManager::Get()->maxPlaybackGroups.GetFoundValue(found);
        {
            SoundEventInstance *instance = self;
            list->push_back(instance);
        }
    }
    else
    {
        InstanceList *list = new InstanceList(0);
        {
            InstanceList *value = list;
            SoundManager::Get()->maxPlaybackGroups.Insert(*name, value);
        }
        {
            SoundEventInstance *instance = self;
            list->push_back(instance);
        }
    }
    if (hasProperties)
    {
        self->maxPlaybacks = props.maxPlaybacks;
        if (props.is3D == 1 && props.headRelative == 0 && props.fadeInMs < 100)
        {
            props.fadeInMs = 100;
            self->SetEventProperties(&props);
        }
    }
}

// FUNCTION: 0x005BA530
bool SoundEventInstance::Resolve(const ECBase::ECString &path, bool loadProject, bool precache, bool mode)
{
    ECBase::ECString *name = const_cast<ECBase::ECString *>(&path);
    if (name->empty())
        return false;
    timeSinceStart = -1.0f;
    timeAudible = -1.0f;
    bool resolved = false;
    if (content)
    {
        if (loadProject)
        {
            ECBase::ECString project;
            int pos = (int)name->find_first_of(L"/", 0);
            if (pos >= 0)
            {
                project = name->Left(pos);
            }
            holdsProject = SoundManager::Get()->LoadProject(&project, precache);
            projectName = project;
        }
        {
            SoundManager::SoundSettings settings = GetSoundSettings(SoundManager::Get());
            const int limit = settings.listener.maxAmbientVoices;
            if (limit >= 0 && content->IsAmbientVO(name) && SoundManager::Get()->ambientVoicesPlaying >= limit)
                return false;
        }
        LoadResolvedEvent(this, name, mode, resolved);
        if (resolved)
        {
            static ECBase::ECString s_useMaxPlaybacksFix(L"UseMaxPlaybacksFix");
            int fix = -1;
            GetProperty(&s_useMaxPlaybacksFix, &fix);
            if (fix == 1)
                useMaxPlaybacksFix = 1;
            EventProperties props;
            bool hasProperties = GetEventProperties(&props, false);
            if (hasProperties)
            {
                maxDistance = props.maxDistance;
                is3D = props.is3D;
                headRelative = props.headRelative;
            }
            {
                ECBase::ECString time(L"time");
                timeParamIndex = GetParameterIndex(&time);
            }
            ApplyPlaybackLimit(this, name, hasProperties, props);
            GetLengthMs(&lengthMs, false);
            ParseEventParameters();
            {
                ECBase::ECString category;
                GetCategoryName(category);
                if (category == L"VOnarration" || category == L"VOconversation")
                    occludable = 0;
                if (category == L"music")
                {
                    ECBase::ECString group;
                    GetGroupName(&group);
                    if (group != L"cutscene")
                        return false;
                }
            }
        }
    }
    return resolved;
}

typedef WStringMap<CategoryDuckingEvent *> CategoryMap;

static __forceinline const SoundManager::SoundSettings &Settings(const SoundManager *manager)
{
    return manager->settings;
}

struct FindResultPlacementTag
{
};

__forceinline void *operator new(size_t, unsigned char *p, FindResultPlacementTag)
{
    return p;
}

#pragma strict_gs_check(on)

// FUNCTION: 0x005BAC80
bool SoundEventInstance::Start(bool startPaused, bool cutsceneScale)
{
    typedef SoundManager::SoundSettings SoundSettings;
    // VC8 copies the contiguous settings block before OnStart.
    float settingsSnapshot[sizeof(SoundSettings) / sizeof(float)];
    if (content != 0)
    {
        memcpy(settingsSnapshot, &Settings(SoundManager::Get()), sizeof(settingsSnapshot));
        OnStart();
        if (musicTrack.name.size() != 0)
        {
            if (SoundManager::Get()->music != 0)
            {
                MusicController *mc = SoundManager::Get()->music;
                mc->PlayTrack(&musicTrack);
            }
        }
        struct
        {
            __declspec(align(4)) unsigned char searchStorage[sizeof(CategoryMap::FindResult)];
            ECBase::ECString name;
        } category;
        if (content->EnsureEventLoaded())
        {
            ApplyEventProperties();
            GetCategoryName(category.name);
            if (cutsceneScale)
            {
                int m = SoundManager::Get()->gameMode;
                if (m == 4 || m == 5)
                {
                    int idx = category.name.Find(L"VO", 0);
                    if (idx < 0 && distanceScale == 1.0f)
                    {
                        if (category.name != L"CRambient_ss")
                        {
                            if (category.name != L"dog_main")
                            {
                                if (category.name != L"dog_ambient")
                                {
                                    const size_t scaleIndex =
                                        offsetof(SoundSettings, conversationDistanceScale) / sizeof(float);
                                    distanceScale = settingsSnapshot[scaleIndex];
                                    ApplyMaxDistanceScale();
                                }
                            }
                        }
                        {
                            ECBase::ECString p(L"cutscene");
                            SetParameter(&p, 1.0f, 0);
                        }
                    }
                }
            }
            SoundManager::Get()->TestOcclusion(this, true);
            EclipsePrivate::CContent *c = content;
            if (c->Play(startPaused))
            {
                notWanted = 0;
                SoundEventInstance *self = this;
                SoundManager::Get()->liveInstances.FindOrAppend(self);
                timeSinceStart = 0.0f;
                if (category.name.size() != 0)
                {
                    const CategoryMap::FindResult *__restrict found =
                        new (category.searchStorage, FindResultPlacementTag())
                            CategoryMap::FindResult(SoundManager::Get()->categoryDuckingEvents.Find(category.name));
                    CategoryMap::FindResult entry;
                    entry.it = found->it;
                    entry.found = found->found;
                    if (entry.found)
                    {
                        CategoryDuckingEvent *event = SoundManager::Get()->categoryDuckingEvents.GetFoundValue(entry);
                        event->count += 1;
                    }
                }
                if (content->IsPlaying(true))
                {
                    timeAudible = 0.0f;
                    GetLengthMs(&lengthMs, false);
                }
            }
        }
        else
        {
            return false;
        }
    }
    if (timeSinceStart >= 0.0f)
        return true;
    return false;
}

#pragma strict_gs_check(off)

// From src/Audio/0x005BAF30_SoundEventInstance_PinProject.cpp
// FUNCTION: 0x005BAF30
void SoundEventInstance::PinProject(bool pin)
{
    if (ownedByManager == 0 && holdsProject == 0 && pin)
    {
        ECBase::ECString path;
        if (GetEventPath(&path))
        {
            int n = (int)path.find_first_of(L"/", 0);
            if (n >= 0)
            {
                typedef ECBase::ECString &(ECBase::ECString::*CopyAssignment)(const ECBase::ECString &);
                const CopyAssignment copy = &ECBase::ECString::operator=;
                (projectName.*copy)(path.Left(n));
            }
            holdsProject = SoundManager::Get()->LoadProject(&projectName, false);
        }
    }
    ownedByManager = 1;
}

static const unsigned int projectNameColumn = 0xb49ca166;

static const unsigned int precacheColumn = 0x0c64ddba;

typedef ECBase::ECDynArray<ProjectPair> ProjectList;

static __forceinline const ECBase::ECString &PathCopySource(const ECBase::ECString &name)
{
    return name;
}

static __forceinline bool HasProject(ProjectList &projects, const ECBase::ECString &name)
{
    for (unsigned i = 0; i < projects.InlineSize(); ++i)
    {
        _ReadWriteBarrier();
        if (projects[i].first == name)
            return true;
    }
    return false;
}

// FUNCTION: 0x005BB040
bool SoundManager::SyncProjects()
{
    if (!g_rules)
        return false;
    C2DASource *table = g_rules->gdaStore->FindTable(0x9d);
    if (!table)
        return false;

    int current = 0, next = 0;
    GetMemoryStats(&current, 0);
    ECBase::ECString name;
    for (unsigned i = 0; i < tableProjects.InlineSize();)
    {
        ECBase::ECString project(tableProjects[i].first);
        bool found = false;
        int rows = table->vf14();
        for (int row = 0; row < rows; ++row)
        {
            if (table->GetStringByRowIndex(row, projectNameColumn, &name) && name == project)
            {
                found = true;
                break;
            }
        }

        bool changed = false;
        if (found)
        {
            ECBase::ECString oldPath(tableProjects[i].second);
            ECBase::ECString path(PathCopySource(project + L".fev"));
            ECResMan::Manager()->ResolveFilePath(&path);
            if (oldPath != &path)
                changed = true;
        }
        if (!found || changed)
        {
            if (UnloadProject(&project, 0))
            {
                GetMemoryStats(&next, 0);
                current = next;
            }
            tableProjects.RemoveAt(i);
        }
        else
        {
            ++i;
        }
    }

    int rows = table->vf14();
    for (int row = 0; row < rows; ++row)
    {
        if (!table->GetStringByRowIndex(row, projectNameColumn, &name) || name.empty())
            continue;
        if (HasProject(tableProjects, name))
            continue;

        unsigned char precache = 0;
        table->GetBoolByRowIndex(row, precacheColumn, &precache);
        if (LoadProject(&name, precache))
        {
            do
            {
                ECBase::ECString path(PathCopySource(name + L".fev"));
                ECResMan::Manager()->ResolveFilePath(&path);
                tableProjects.push_back(ProjectPair(name, path));
                GetMemoryStats(&next, 0);
                current = next;
            } while (false);
        }
    }
    return true;
}

// From src/Audio/0x005BB510_MusicController_SetTheme.cpp
// FUNCTION: 0x005BB510
bool MusicController::SetTheme(ECBase::ECString &name, bool oneShot)
{
    if (!initialised || musicDisabled || name.size() == 0)
    {
        StopTheme(0);
        return false;
    }
    if (theme == 0)
    {
        theme = new MusicThemeWrapper();
    }
    else if (name == themeName)
    {
        return true;
    }
    if (theme->SetTheme(name, 5))
    {
        SetVolume(volume);
        themeName = name;
        oneShotTheme = oneShot;
        if (!oneShot)
        {
            returnTheme = name;
        }
    }
    lastMode = -1;
    return true;
}

// From src/Audio/0x005BB630_MusicController_Update.cpp
// FUNCTION: 0x005BB630
void MusicController::Update(float dt)
{
    int mode = SoundManager::Get()->gameMode;
    if (!theme)
        return;

    if (mode != 9 && pendingStateDelay >= 0.0f)
    {
        pendingStateDelay -= dt;
        if (pendingStateDelay <= 0.0f)
        {
            pendingStateDelay = -1.0f;
            theme->SetMusicState(pendingState);
        }
    }

    if (lastMode != mode)
    {
        if (lastMode == 9)
            RestartTheme();
        pendingTrack.delay = -1.0f;
        if (mode == 1)
        {
            static ECBase::ECString s_combatTrack(L"combat");
            if (lastMode == 5 || lastMode == 4 || lastMode == 3)
            {
                pendingTrack.delay = 6.0f;
                pendingTrack.name = s_combatTrack;
                pendingTrack.returnToMain = false;
            }
            else
            {
                theme->SetTrack(&s_combatTrack, false, false);
            }
        }
        else if (mode == 5)
        {
            if (lastMode != 4)
            {
                static ECBase::ECString s_mainTrack5(L"main");
                theme->SetTrack(&s_mainTrack5, false, false);
            }
        }
        else if (mode == 4)
        {
            if (lastMode != 5)
            {
                static ECBase::ECString s_mainTrack4(L"main");
                theme->SetTrack(&s_mainTrack4, false, false);
            }
        }
        else if (mode == 0 || mode == 8)
        {
            static ECBase::ECString s_mainTrack0(L"main");
            theme->SetTrack(&s_mainTrack0, false, false);
        }
        else if (mode == 2)
        {
            static ECBase::ECString s_deathTrack(L"death");
            theme->SetTrack(&s_deathTrack, false, false);
        }
        else if (mode == 11)
        {
            static ECBase::ECString s_chargenTrack(L"chargen");
            theme->SetTrack(&s_chargenTrack, false, false);
        }
        lastMode = mode;
    }
    else if (pendingTrack.delay >= 0.0f)
    {
        pendingTrack.delay -= dt;
        if (pendingTrack.delay <= 0.0f)
        {
            pendingTrack.delay = -1.0f;
            if (pendingTrack.name.size() != 0)
            {
                theme->SetTrack(&pendingTrack.name, pendingTrack.returnToMain, false);
                pendingTrack.name.Assign(L"");
            }
        }
    }

    if (oneShotTheme && theme->HasTrackEnded())
    {
        SetTheme(returnTheme, false);
        oneShotTheme = 0;
    }

    theme->Update(dt, mode == 5 || mode == 4);
}

static __forceinline bool SetThemeNamed(MusicController *controller, const ECBase::ECString &name)
{
    return controller->SetTheme(*TrackArgument(name), false);
}

// FUNCTION: 0x005BBA20
void MusicController::StartCreditsMusic()
{
    if (endOfGameCredits != 0)
    {
        SetThemeNamed(this, L"music/_EndOfGameCredits");
    }
    else
    {
        if (theme == 0)
            return;
        if (creditsUseChargenTrack != 0)
        {
            theme->SetTrack(TrackArgument(L"chargen"), false, false);
        }
        else
        {
            theme->SetTrack(TrackArgument(L"credits_df"), false, false);
        }
    }
}

// FUNCTION: 0x005BBB00
void MusicController::EndCreditsMusic()
{
    if (endOfGameCredits != 0)
    {
        {
            SetThemeNamed(this, L"music/_menu");
        }
        endOfGameCredits = 0;
    }
    else if (theme != 0)
    {
        theme->SetTrack(TrackArgument(L"main"), false, false);
    }
}

// FUNCTION: 0x005BBBD0
bool SoundManager::EventExists(void *name)
{
    SoundEventInstance inst;
    int zero = 0;
    if (inst.content->LoadEvent(static_cast<const ECBase::ECString *>(name), zero, zero != 0))
    {
        return true;
    }
    ECBase::ECString folder;
    ECBase::ECString sub;
    int slash = (int)static_cast<ECBase::ECString *>(name)->find_last_of(L"/", 0xffffffff);
    if (slash >= zero)
    {
        int next = slash + 1;
        folder = static_cast<ECBase::ECString *>(name)->Left(next).ToLowerAscii();
        sub = static_cast<const ECBase::ECString *>(name)->CheckedSubstring(static_cast<unsigned>(next), 0xffffffff);
    }
    if (folder.Find(L"/vo/", 0) > 0)
    {
        ECBase::ECString cat;
        unsigned char *pb;
        int i = 0;
        do
        {
            ECBase::ECString::Format(&cat, L"%s%s", folder.c_str(), g_voiceCategoryNames[i]);
            if (inst.content->LoadEvent(&cat, 0, true))
            {
                if (inst.GetProperty(&g_allLinesListName, &pb))
                {
                    ECBase::PoolCharString d = sub.ToNarrow();
                    const char *dp = d.c_str();
                    unsigned char buf[16];
                    int n = 0;
                    unsigned char c;
                    const unsigned char *p = pb;
                    do
                    {
                        c = *p;
                        if (c == 0 || c == 0x3b)
                        {
                            buf[n] = 0;
                            if (strcmp((const char *)buf, dp) == 0)
                            {
                                _ReadWriteBarrier();
                                return true;
                            }
                            n = 0;
                        }
                        else
                        {
                            buf[n] = c;
                            n++;
                            if (n > 0xf)
                                n = 0xf;
                        }
                        p++;
                    } while (c != 0);
                    _ReadWriteBarrier();
                }
            }
            i++;
        } while (i < 4);
    }
    return false;
}

// FUNCTION: 0x005BBF60
void SoundManager::Shutdown()
{
    StopAllEmitters();
    if (music)
    {
        delete music;
        music = 0;
    }
    if (projects)
    {
        delete projects;
        projects = 0;
    }
    if (renderer)
    {
        delete renderer;
        renderer = 0;
    }
    initialised = 0;
    if (s_instance)
    {
        delete s_instance;
        s_instance = 0;
    }
}

// From src/Audio/0x005BBFF0_SoundManager_UpdatePlaybackLimits.cpp
// FUNCTION: 0x005BBFF0
void SoundManager::UpdatePlaybackLimits()
{
    __declspec(align(16)) struct
    {
        float x, y, z, w;
    } lpos;
    const float *rp = &renderer->listenerPosition.x;
    lpos.x = rp[0];
    lpos.y = rp[1];
    lpos.z = rp[2];

    WStringMap<InstanceVec *>::Iterator it;
    maxPlaybackGroups.Begin(it);
    if (it.valid)
    {
        do
        {
            InstanceVec *v = maxPlaybackGroups.Value(it);
            int maxPlay = 0;
            union {
                unsigned n;
                float cutoff;
            };
            if (v->RawFirst() == 0)
                (volatile unsigned &)n = 0;
            else
                (volatile unsigned &)n = v->size();
            {
                unsigned i = 0;
                __declspec(align(16)) float d[4];
                volatile float len;
                if (n > 0)
                {
                    do
                    {
                        SoundEventInstance *p = (*v)[i];
                        Math::Vector4f pos;
                        p->GetPosition(&pos);
                        *(__m128 *)d = _mm_sub_ps(*(__m128 *)&pos, *(const __m128 *)&lpos);
                        volatile float dot = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
                        len = (float)sqrt((double)dot);
                        p->listenerDistance = len;
                        if (p->maxPlaybacks > 0)
                            maxPlay = p->maxPlaybacks;
                        i++;
                    } while (i < n);
                }
            }
            std::sort(v->begin(), v->end(), SoundEventInstance::LessByDistance);

            cutoff = 0.0f;
            int sz = (int)v->size();
            if (sz >= maxPlay && maxPlay > 0)
            {
                cutoff = (*v)[maxPlay - 1]->listenerDistance;
            }
            for (int k = (int)v->size() - 1; k >= 0; --k)
            {
                SoundEventInstance *p = (*v)[k];
                bool stop = false;
                if (k < maxPlay)
                {
                    if (!p->IsPlaying(0))
                    {
                        if (p->notWanted == 0 && p->listenerDistance < p->maxDistance * 1.100000023841858 + 2.0)
                        {
                            p->Start(0, false);
                            p->notWanted = 0;
                        }
                        continue;
                    }
                    else
                    {
                        if (!(p->listenerDistance < 0.0f))
                            continue;
                        if (p->notWanted != 0)
                            continue;
                        stop = true;
                    }
                }
                else
                {
                    float diff = p->listenerDistance - cutoff;
                    if (p->notWanted == 0 && diff > 0.5f && p->IsValid())
                        stop = true;
                    else
                        continue;
                }
                if (stop)
                {
                    p->Stop(0);
                    p->notWanted = 0;
                }
            }
            maxPlaybackGroups.Next(it);
        } while (it.valid);
    }
}

// FUNCTION: 0x005BC2F0
void SoundManager::ApplyVolumeOptions(const SoundOptions *options)
{
    const wchar_t **p;
    const SoundOptions *pvVar3 = options;
    float gain;
    MusicController *pMVar1;
    if (voiceSlider != pvVar3->voiceSlider || voiceOff != pvVar3->voiceOff)
    {
        gain = VolumeSliderToDecibels(pvVar3->voiceSlider);
        if (pvVar3->voiceOff != 0)
        {
            gain = -60.0f;
        }
        gain = DecibelsToGain(gain);
        p = g_voiceCategoryNames;
        do
        {
            SetCategory(StringArgument(*p), 0, &gain, 0);
        } while ((int)(++p) < (int)(g_voiceCategoryNames + 4));
        SetCategory(StringArgument(ECBase::ECString(L"CRambient_ss")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"hespith_duck")), 0, &gain, 0);
    }
    if (soundSlider != pvVar3->soundSlider || soundOff != pvVar3->soundOff)
    {
        gain = VolumeSliderToDecibels(pvVar3->soundSlider);
        if (pvVar3->soundOff != 0)
        {
            gain = -60.0f;
        }
        gain = DecibelsToGain(gain);
        SetCategory(StringArgument(ECBase::ECString(L"footsteps")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"movement")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"gui")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"combat")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"vfx")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"placeables")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"ambient")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"vfxambient")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"unducked")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"cutscene")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"amb_oneshots")), 0, &gain, 0);
        SetCategory(StringArgument(ECBase::ECString(L"dog_main")), 0, &gain, 0);
    }
    if ((musicSlider != pvVar3->musicSlider || musicOff != pvVar3->musicOff) && (pMVar1 = music) != 0)
    {
        gain = VolumeSliderToDecibels(pvVar3->musicSlider);
        if (pvVar3->musicOff != 0)
        {
            gain = -60.0f;
        }
        pMVar1->optionsVolume = DecibelsToGain(gain);
        music->SetVolume(music->volume);
        if (gain <= -60.0)
        {
            {
                StopByPath(StringArgument(L"audio_categories/ducking/OnCombatMusic"));
            }
            {
                StopByPath(StringArgument(L"audio_categories/ducking/OnExploreMusic"));
            }
        }
    }
    *(SoundOptions *)&soundOff = *pvVar3;
}

// FUNCTION: 0x005BC7F0
bool SoundManager::PlayOneShot(ECBase::ECString *path, void *pos, bool loadProject, SoundPlayParams *params)
{
    bool result = false;
    SoundEventInstance *inst = 0;
    if (path->size() == 0)
    {
        return false;
    }
    else
    {
        inst = new SoundEventInstance();
        if (inst->Resolve(*path, loadProject, false, 0))
        {
            inst->PinProject(false);
            if (pos != 0)
            {
                inst->Set3DPosition((const Math::Vector4f *)pos);
            }
            bool cutscene = false;
            if (params != 0)
            {
                if (params->flags & 1)
                {
                    inst->SetVolume(params->volume);
                }
                if (params->flags & 2)
                {
                    inst->SetPitchOffset(params->pitch);
                }
                cutscene = (params->flags & 4) > 0;
                if (params->flags & 8)
                {
                    inst->occludable = params->occludable;
                }
                if (params->flags & 0x10)
                {
                    inst->SetParameter(&params->text, params->paramValue, 0);
                }
            }
            if (inst->Start(0, cutscene))
            {
                result = true;
            }
        }
        if (!result && inst != 0)
        {
            delete inst;
        }
    }
    return result;
}

// FUNCTION: 0x005BC940
bool SoundManager::PlayOnEmitter(void *path, void *emitter, void *params)
{
    ECBase::ECString *name = static_cast<ECBase::ECString *>(path);
    if (name->empty())
    {
        return false;
    }
    bool result = false;
    SoundEventInstance *inst = new SoundEventInstance();
    if (inst->Resolve(*name, false, false, 0))
    {
        inst->PinProject(false);
        SoundEmitter *owner = (SoundEmitter *)emitter;
        owner->AttachInstance(inst);
        SoundPlayParams *p = (SoundPlayParams *)params;
        bool cutsceneScale = false;
        if (p != 0)
        {
            if (p->flags & 1)
            {
                inst->SetVolume(p->volume);
            }
            if (p->flags & 2)
            {
                inst->SetPitchOffset(p->pitch);
            }
            cutsceneScale = (int)(p->flags & 4) > 0;
            if (p->flags & 8)
            {
                inst->occludable = p->occludable;
            }
            if (p->flags & 0x10)
            {
                inst->SetParameter(&p->text, p->paramValue, 0);
            }
        }
        if (inst->Start(0, cutsceneScale))
        {
            result = true;
            goto done;
        }
        SoundEventInstance *failed = inst;
        owner->instances.RemoveValue(failed);
    }
    if (inst != 0)
    {
        delete inst;
    }
done:
    return result;
}

// FUNCTION: 0x005BCAB0
bool SoundManager::PlayWeaponHitSound(int soundMatType, int surfaceMaterial, Math::Vector4f *position)
{
    ECBase::ECString material;
    if (g_rules->GetString(0x9c, surfaceMaterial, 0xb49ca166, &material))
    {
        if (material.size() == 0 || material == "INVALID")
        {
            material = ECBase::ECString("Unknown");
        }

        unsigned column = material.Trim(L" \t").ToLowerAscii().Crc32();
        ECBase::ECString path;
        if (GetStringByRowId(0x9a, soundMatType, column, &path))
        {
            return PlayOneShot(&path, position, false, 0);
        }
    }
    return false;
}

// From src/Audio/0x005BCCD0_MusicController_UpdateDucks.cpp
// FUNCTION: 0x005BCCD0
void MusicController::UpdateDucks()
{
    bool playing = IsThemePlaying();
    ECBase::ECString track;
    if (theme != 0)
        theme->GetCurrentTrackName(&track);
    if (themePlayingSeen == playing)
    {
        if (!(seenTrack != &track))
            goto store;
    }
    if (track == L"main")
    {
        if (playing)
        {
            if (optionsVolume > 0.0f)
            {
                {
                    ECBase::ECString name(L"audio_categories/ducking/OnExploreMusic");
                    SoundManager::Get()->PlayOneShot(&name, 0, false, 0);
                }
                {
                    ECBase::ECString name(L"audio_categories/ducking/OnCombatMusic");
                    SoundManager::Get()->StopByPath(&name);
                }
            }
            goto checkplaying;
        }
        goto both;
    }
    if (track == L"combat")
    {
        if (!playing)
            goto both;
        if (!(optionsVolume > 0.0f))
            goto checkplaying;
        {
            ECBase::ECString name(L"audio_categories/ducking/OnCombatMusic");
            SoundManager::Get()->PlayOneShot(&name, 0, false, 0);
        }
        {
            const ECBase::ECString &name = ECBase::ECString(L"audio_categories/ducking/OnExploreMusic");
            SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&name));
        }
        goto checkplaying;
    }
    {
        const ECBase::ECString &name = ECBase::ECString(L"audio_categories/ducking/OnCombatMusic");
        SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&name));
    }
    {
        ECBase::ECString name(L"audio_categories/ducking/OnExploreMusic");
        SoundManager::Get()->StopByPath(&name);
    }
checkplaying:
    if (playing)
        goto store;
both: {
    const ECBase::ECString &name = ECBase::ECString(L"audio_categories/ducking/OnCombatMusic");
    SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&name));
}
    {
        const ECBase::ECString &name = ECBase::ECString(L"audio_categories/ducking/OnExploreMusic");
        SoundManager::Get()->StopByPath(const_cast<ECBase::ECString *>(&name));
    }
store:
    seenTrack = track;
    themePlayingSeen = playing;
}

// FUNCTION: 0x005BCF60
void SoundManager::LoadCategoryDuckingEvents()
{
    ECBase::ECDynArray<ECBase::ECString> categories(0);
    GetProjectEventNames(ECBase::ECString(L"audio_categories"), &categories);
    unsigned count = categories.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ECBase::ECString name(categories[i]);
        ECBase::ECString prefix(L"/CategoryDucking/");
        int pos = name.find(prefix, 0);
        if (pos > 0)
        {
            unsigned prefixLength = prefix.size();
            ECBase::ECString *sourcePtr;
            if (i < categories.InlineSize())
            {
                sourcePtr = &categories.RawFirst()[i];
            }
            else
            {
                _ReadWriteBarrier();
                sourcePtr = &ECBase::ECDynArray<ECBase::ECString>::s_default;
            }
            ECBase::ECString sub = sourcePtr->CheckedSubstring(prefixLength + pos, 0xffffffff);
            CategoryDuckingEvent *entry = new CategoryDuckingEvent();
            CategoryDuckingEvent *const value = entry;
            SoundEventInstance *inst = new SoundEventInstance();
            entry->instance = inst;
            inst->CreateContent();
            if (entry->instance->Resolve(name, false, false, 0))
            {
                categoryDuckingEvents.Insert(sub, value);
            }
            else
            {
                delete entry->instance;
                delete entry;
            }
        }
    }
}

// FUNCTION: 0x005BD220
void SoundManager::UpdateDucking(float dt)
{
    if (previousGameMode != gameMode)
    {
        switch (gameMode)
        {
        default:
            break;
        case 4:
            if (previousGameMode != 5)
                PlayOneShot(StringArgument(L"audio_categories/ducking/OnCutscene"), 0, false, 0);
            break;
        case 5:
            if (previousGameMode != 4)
                PlayOneShot(StringArgument(L"audio_categories/ducking/OnCutscene"), 0, false, 0);
            break;
        case 2:
            PlayOneShot(StringArgument(L"audio_categories/ducking/OnDeath"), 0, false, 0);
            break;
        case 9:
            PlayOneShot(StringArgument(L"audio_categories/ducking/OnGameLoading"), 0, false, 0);
            break;
        }
        switch (previousGameMode)
        {
        case 4:
            if (gameMode != 5)
                StopByPath(StringArgument(L"audio_categories/ducking/OnCutscene"));
            break;
        case 5:
            if (gameMode != 4)
                StopByPath(StringArgument(L"audio_categories/ducking/OnCutscene"));
            break;
        case 2:
            StopByPath(StringArgument(L"audio_categories/ducking/OnDeath"));
            break;
        case 9:
            StopByPath(StringArgument(L"audio_categories/ducking/OnGameLoading"));
            break;
        }
    }
    if (music)
    {
        music->UpdateDucks();
    }
    WStringMap<CategoryDuckingEvent *>::Iterator it;
    categoryDuckingEvents.Begin(it);
    if (it.valid)
    {
        do
        {
            CategoryDuckingEvent *e = categoryDuckingEvents.Value(it);
            if (e->count > 0)
                e->instance->Start(0, false);
            else
                e->instance->Stop(0);
            categoryDuckingEvents.Next(it);
        } while (it.valid);
    }
    ECBase::ECString empty(L"");
    float gain = 1.0f;
    float pitch = 0.0f;
    SetCategory(&empty, &gain, 0, &pitch);
    unsigned int n = liveInstances.size();
    for (unsigned int i = 0; i < n; i++)
    {
        SoundEventInstance **p = &liveInstances[i];
        if (*p)
            (*p)->UpdateDucks(dt);
    }
}

// FUNCTION: 0x005BD660
bool SoundManager::Initialize(bool a, bool b, void *c)
{
    if (initialised != 0)
    {
        return true;
    }
    settings.output.forceStereo = b;
    LoadSoundSettings();
    if (renderer == 0)
    {
        renderer = EclipsePrivate::CreateContentRenderer_FMOD();
        if (renderer == 0)
        {
            goto LAB_end;
        }
    }
    if (projects == 0)
    {
        projects = new SoundProjectMap();
    }
    // The renderer reads its settings from the contiguous option fields.
    if (!renderer->Init(reinterpret_cast<class ::Settings *>(&settings), a, c))
    {
        Shutdown();
        goto LAB_end;
    }
    allowMusicProjectLoad = a;
    if (!projects->Initialize())
    {
        Shutdown();
        goto LAB_end;
    }
    if (music == 0)
    {
        music = new MusicController();
        music->Initialize(false);
    }
    initialised = 1;
LAB_end:
    LoadCategoryDuckingEvents();
    ECBase::ECDynArray<ECBase::ECString> v(0);
    int i = 3;
    do
    {
        v.push_back(ECBase::ECString(L"force_generic"));
        i = i - 1;
    } while (i != 0);
    Get()->SetReverbPresets(&v);
    v.Clear(false);
    i = 3;
    do
    {
        v.push_back(ECBase::ECString(L""));
        i = i - 1;
    } while (i != 0);
    Get()->SetReverbPresets(&v);
    return initialised;
}

// FUNCTION: 0x005BD880
void SoundManager::Update(int mode, float dt)
{
    previousGameMode = gameMode;
    gameMode = mode;

    if (renderer)
    {
        UpdateDucking(dt);
        occlusionCache.Invalidate();
        ambientVoicesPlaying = 0;

        for (unsigned i = 0; i < liveInstances.size(); ++i)
        {
            SoundEventInstance *inst = liveInstances[i];
            if (!inst)
                continue;

            inst->SmoothOcclusion(dt);
            if (inst->timeSinceStart >= 0.0f)
                inst->timeSinceStart += dt;

            if (gameMode != 4 && gameMode != 5 && inst->distanceScale != 1.0f)
            {
                inst->distanceScale = 1.0f;
                inst->ApplyMaxDistanceScale();
                inst->SetParameter(StringArgument(L"cutscene"), 0.0f, 0);
            }

            if (!inst->IsPlaying(1))
            {
                inst->occlusionSnap = true;
                if (inst->timeSinceStart >= 0.0f && inst->lengthMs > 0)
                    inst->OnStop();

                if (inst->ownedByManager && ((inst->timeAudible >= 0.0f && inst->timeSinceStart >= 0.0f) ||
                                             (inst->timeAudible < 0.0f && inst->timeSinceStart >= 2.0f)))
                {
                    bool keep = false;
                    EclipsePrivate::ParamInfo info;
                    if (inst->timeParamIndex >= 0 && inst->GetParameterInfoByIndex(inst->timeParamIndex, &info) &&
                        inst->timeSinceStart < info.rangeMax)
                        keep = true;

                    unsigned count = inst->ducks.size();
                    for (unsigned j = 0; j < count; ++j)
                    {
                        if (inst->ducks[j]->state != 4)
                        {
                            keep = true;
                            break;
                        }
                    }

                    if (inst->pauseCategories.empty() && !keep)
                    {
                        delete inst;
                        --i;
                    }
                }
            }
            else
            {
                EclipsePrivate::ParamInfo info;
                if (inst->ownedByManager && inst->timeParamIndex >= 0 &&
                    inst->GetParameterInfoByIndex(inst->timeParamIndex, &info) &&
                    inst->timeSinceStart >= info.rangeMax + 3.0)
                    inst->Stop(0);

                ECBase::ECString category;
                inst->GetCategoryName(category);
                if (category == L"VOambient" || category == L"VOambient_ss" || category == L"CRambient_ss")
                    ++ambientVoicesPlaying;

                if (inst->timeAudible < 0.0f)
                    inst->timeAudible = dt;
                else
                    inst->timeAudible += dt;

                TestOcclusion(inst, false);
                inst->ApplyVolumeAndPitch();
            }
        }
    }

    if (initialised)
    {
        UpdatePlaybackLimits();
        unsigned count = emitters.size();
        for (unsigned i = 0; i < count; ++i)
        {
            SoundEmitter *emitter = emitters[i];
            if (emitter)
                emitter->FlushTransformToInstances();
        }
        music->Update(dt);
        renderer->Update(dt);
    }
}

// File-scope math constants in .rdata (0x00AFEB94..0x00AFEB9B) preceding SoundManager::s_listenerBalance.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kSoundManagerEpsilon = 0.000001f; // 0x00AFEB94
extern const float kSoundManagerPi = 3.1415927f;     // 0x00AFEB98

const float SoundManager::s_listenerBalance = 0.17f;

const float SoundManager::s_stealthDuckingDecibels = -12.0f;

const wchar_t *g_voiceCategoryNames[4] = {L"VOconversation", L"VOambient", L"VOambient_ss", L"VOnarration"};

SoundManager *SoundManager::s_instance;

template <class T> T &WStringMap<T>::GetFoundValue(const FindResult &result)
{
    return result.found ? result.it->second : defaultValue;
}
