// The original translation unit of the object 0x005B5E70..0x005BDCE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <math.h>
#include "CClientExoApp.h"
#include "SoundManager.h"
#include "CCCreature.h"

namespace Audio
{
float __stdcall VolumeSliderToDecibels(float slider);

}

extern const float DAT_00AE7110;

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

#include "SoundEventInstance.h"
#include "EclipsePrivate/CContent.h"
#include "EclipsePrivate/CContentRenderer.h"
#include "Quaternion.h"
#include "ECBase/ECString.h"
#include "SoundDuck.h"
#include "ECBase/ECDynArray.h"
#include "MusicController.h"
#include "WStringMap.h"
#include <stddef.h>
#include <string.h>
#include "ECBase/ECDynArrayOps.h"

template __declspec(noinline) ECBase::PoolCharString::~basic_string() throw();

// The destructor's member and group cleanup as the exe has it: the pointer
// arrays' vector _Tidy (0x0046C760) called directly, the string array's ~vector
// (0x004072E0) out of line.

extern const wchar_t *g_voiceCategoryNames[4];

ECBase::ECString g_allLinesListName(L"all_lines_list");

// From src/Audio/0x005B6110_Audio_DecibelsToGain.cpp
// FUNCTION: 0x005B6110
float SoundManager::DecibelsToGain(float decibels)
{
    float t = decibels / 20.0;
    float g = (float)pow(10.0, (double)t);
    *(volatile float *)&g = g;
    if (DAT_00AE7110 >= g)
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
        __declspec(align(16)) float out[4];
        __declspec(align(16)) float v[4];
        v[0] = 0.0f;
        v[1] = 1.0f;
        v[2] = 0.0f;
        Quaternion::RotateVector(reinterpret_cast<Vector3 *>(out), reinterpret_cast<const Quaternion *>(quat_xyzw),
                                 reinterpret_cast<const Vector3 *>(v));
        content->Set3DOrientation(out);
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
        SoundDuck *d = *ducks.GetOrDefault(i);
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
        (*ducks.GetOrDefault(i))->OnStop();
    unsigned m = pauseCategories.size();
    for (unsigned j = 0; j < m; ++j)
        SoundManager::Get()->SetCategoryPaused(*pauseCategories.GetOrDefault(j), false);
    pauseCategories.Clear(false);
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
            const CategoryMap::FindResult *found =
                &(const CategoryMap::FindResult &)SoundManager::Get()->categoryDuckingEvents.Find(category);
            const CategoryMap::Map::iterator position = found->it;
            CategoryMap::FindResult entry(position, found->found);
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
            const wchar_t *p = prefix.c_str();
            ECBase::ECString::Format(&path, L"%s%s", p, g_voiceCategoryNames[i]);
            if (self->content->LoadEvent(&path, mode, true))
            {
                const char *lines;
                int index = -1;
                if (self->GetProperty(&g_allLinesListName, &lines))
                {
                    ECBase::PoolCharString lineName = suffix.ToNarrow();
                    const char *target = lineName.c_str();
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
                    typedef CategoryMap::FindResult *(CategoryMap::*FindInto)(CategoryMap::FindResult *,
                                                                              const ECBase::ECString &);
                    const FindInto findInto = reinterpret_cast<FindInto>(&CategoryMap::Find);
                    CategoryMap::FindResult *storage =
                        reinterpret_cast<CategoryMap::FindResult *>(category.searchStorage);
                    const CategoryMap::FindResult *__restrict found =
                        (SoundManager::Get()->categoryDuckingEvents.*findInto)(storage, category.name);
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

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
