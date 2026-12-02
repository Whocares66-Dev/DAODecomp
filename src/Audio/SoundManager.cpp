#include "SoundManager.h"
#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "Math/Vector3.h"
#include "Quaternion.h" // verified class header (tools/adopt.py)
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "SoundEventInstance.h"
#include "SoundEmitter.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "EclipsePrivate/CContentBank.h"
#include "SoundProjectMap.h" // verified class header (tools/adopt.py)
#include <stdlib.h>
#include <vector>
#include "WStringMap.h"
#include <map>
#include <string>
#include <math.h>
#include <algorithm>
#include "MusicController.h"
#include "SoundPlayParams.h"
#include "EclipsePrivate/CContent_FMOD.h"
#include "SoundDuck.h"
#include "Stub.h"
#include <new>

// These string-array operations are out of line in the executable.
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &);
template <> ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();

extern const wchar_t *g_voiceCategoryNames[4];
extern ECBase::ECString g_allLinesListName;

static __forceinline ECBase::ECString *StringArgument(const ECBase::ECString &value)
{
    return const_cast<ECBase::ECString *>(&value);
}

struct __declspec(align(16)) Work
{
    float v[3];
    float gap0;
    float fwd[3];
    float gap[1];
    float up[3];
};

extern CRules *g_rules;

extern const wchar_t DAT_00adee0c[];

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

static __forceinline SoundEventInstance *At(InstanceVec *v, unsigned i)
{
    return *v->GetOrDefault(i);
}

static __forceinline unsigned Size(InstanceVec *v)
{
    return v->size();
}

static __forceinline float Dot3(const float *d)
{
    return (d[1] * d[1] + d[0] * d[0]) + d[2] * d[2];
}

static __forceinline float Sqrt(float x)
{
    return (float)sqrt((double)x);
}

static __forceinline float Length(const float *d)
{
    return Sqrt(Dot3(d));
}

static __forceinline void MeasureGroup(InstanceVec *v, const float *listener, int &maxPlay, unsigned n)
{
    unsigned i = 0;
    __declspec(align(16)) float d[4];
    volatile float len;
    if (n > 0)
    {
        do
        {
            SoundEventInstance *p = At(v, i);
            Math::Vector4f pos = p->GetPosition();
            *(__m128 *)d = _mm_sub_ps(*(__m128 *)&pos, *(const __m128 *)listener);
            len = Length(d);
            p->listenerDistance = len;
            if (p->maxPlaybacks > 0)
                maxPlay = p->maxPlaybacks;
            i++;
        } while (i < n);
    }
}

static __forceinline void UpdateGroup(InstanceVec *v, const float *listener)
{
    int maxPlay = 0;
    union {
        unsigned n;
        float cutoff;
    };
    if (v->RawFirst() == 0)
        (volatile unsigned &)n = 0;
    else
        (volatile unsigned &)n = v->size();
    MeasureGroup(v, listener, maxPlay, n);
    std::sort(v->begin(), v->end(), SoundEventInstance::LessByDistance);

    cutoff = 0.0f;
    int sz = (int)Size(v);
    if (sz >= maxPlay && maxPlay > 0)
    {
        cutoff = At(v, maxPlay - 1)->listenerDistance;
    }
    for (int k = (int)Size(v) - 1; k >= 0; --k)
    {
        SoundEventInstance *p = At(v, k);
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
}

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
    typedef void(__thiscall * MemoryStatsMethod)(EclipsePrivate::CContentRenderer *, int *, int *);
    reinterpret_cast<MemoryStatsMethod>((*reinterpret_cast<void ***>(renderer))[19])(renderer, current, maximum);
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
                    settings.unk30 = 1;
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

// FUNCTION: 0x005B61B0
float SoundManager::VolumeSliderToDecibels(float slider)
{
    static float s_fullVolumeSliderThreshold = 9.99f;
    float result = -60.0f;
    if (s_fullVolumeSliderThreshold < slider)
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

    w.v[0] = 0.0f;
    w.v[1] = 1.0f;
    w.v[2] = 0.0f;
    Quaternion::RotateVector(reinterpret_cast<Vector3 *>(w.up), reinterpret_cast<const Quaternion *>(quat),
                             reinterpret_cast<const Vector3 *>(w.v));

    w.v[0] = 0.0f;
    w.v[1] = 0.0f;
    w.v[2] = -1.0f;
    Quaternion::RotateVector(reinterpret_cast<Vector3 *>(w.fwd), reinterpret_cast<const Quaternion *>(quat),
                             reinterpret_cast<const Vector3 *>(w.v));

    SetListenerOrientation(w.up, w.fwd);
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

// From src/Audio/0x005B6F60_SoundManager_GetMaterialLabelHash.cpp
// FUNCTION: 0x005B6F60
unsigned int SoundManager::GetMaterialLabelHash(int tableId, int row)
{
    ECBase::ECString name;
    GetStringByRowId(tableId, row, 0xb49ca166, &name);
    if (name.empty())
    {
        name = ECBase::ECString("Unknown");
    }
    return ((ECBase::ECString &)name.Trim(DAT_00adee0c)).ToLowerAscii().Crc32();
}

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

template void *WStringMap<void *>::FindValue(const ECBase::ECString &key);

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

// From src/Audio/0x005B8630_SoundManager_UnloadProject.cpp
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
        const int entry = *entries->GetOrDefault(i);
        if (entry != last)
        {
            list->push_back(entry);
        }
    }
    return 1;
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

// FUNCTION: 0x005BA090
void SoundManager::StopAllEmitters()
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i)
    {
        SoundEmitter *e = *emitters.GetOrDefault(i);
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
        (*liveInstances.GetOrDefault(i))->GetEventPath(&name);
        if (name == *path)
        {
            (*liveInstances.GetOrDefault(i))->Stop(false);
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
        const wchar_t *const *cur = g_voiceCategoryNames;
        do
        {
            ECBase::ECString::Format(&cat, L"%s%s", folder.c_str(), *cur);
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
            cur++;
        } while (reinterpret_cast<int>(cur) <
                 reinterpret_cast<int>(g_voiceCategoryNames) + static_cast<int>(sizeof(g_voiceCategoryNames)));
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
            UpdateGroup(v, (const float *)&lpos);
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
    if (path->empty())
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
                if (params->unk0 & 1)
                {
                    inst->SetVolume(params->volume);
                }
                if (params->unk0 & 2)
                {
                    inst->SetPitchOffset(params->pitch);
                }
                cutscene = (params->unk0 & 4) > 0;
                if (params->unk0 & 8)
                {
                    inst->occludable = params->occludable;
                }
                if (params->unk0 & 0x10)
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
            if (p->unk0 & 1)
            {
                inst->SetVolume(p->volume);
            }
            if (p->unk0 & 2)
            {
                inst->SetPitchOffset(p->pitch);
            }
            cutsceneScale = (int)(p->unk0 & 4) > 0;
            if (p->unk0 & 8)
            {
                inst->occludable = p->occludable;
            }
            if (p->unk0 & 0x10)
            {
                inst->SetParameter(&p->text, p->paramValue, 0);
            }
        }
        if (inst->Start(0, cutsceneScale))
        {
            result = true;
            goto done;
        }
        reinterpret_cast<ECBase::ECDynArray<void *> &>(owner->instances).RemoveValue(inst);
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
        if (material.empty() || material == "INVALID")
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
            ECBase::ECString &source = ElementOrDefault(categories, i);
            ECBase::ECString sub = source.CheckedSubstring(prefixLength + pos, 0xffffffff);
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
        SoundEventInstance **p = liveInstances.GetOrDefault(i);
        if (*p)
            (*p)->UpdateDucks(dt);
    }
}

// FUNCTION: 0x005BD660
bool SoundManager::Initialize(unsigned int a, unsigned int b, unsigned int c)
{
    if (initialised != 0)
    {
        return true;
    }
    settings.output.forceStereo = (unsigned char)b;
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
    typedef bool(__thiscall * InitFn)(EclipsePrivate::CContentRenderer *, float *, unsigned, unsigned);
    if (!(*reinterpret_cast<InitFn **>(renderer))[1](renderer, &settings.stealthVolumeDb, a, c))
    {
        Shutdown();
        goto LAB_end;
    }
    allowMusicProjectLoad = (unsigned char)a;
    if (!((Stub *)projects)->ReturnTrue())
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

#include "ECResMan/ResMan.h"

static const unsigned int projectNameColumn = 0xb49ca166;
static const unsigned int precacheColumn = 0x0c64ddba;

typedef std::pair<ECBase::ECString, ECBase::ECString> ProjectPair;
typedef ECBase::ECDynArray<ProjectPair> ProjectList;
template __forceinline ProjectPair::pair(const ECBase::ECString &, const ECBase::ECString &);
template __forceinline ProjectPair::~pair();
template <> void std::vector<ProjectPair>::push_back(const ProjectPair &);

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
            ECBase::ECString path(PathCopySource(name + L".fev"));
            ECResMan::Manager()->ResolveFilePath(&path);
            tableProjects.push_back(ProjectPair(name, path));
            GetMemoryStats(&next, 0);
            current = next;
        }
    }
    return true;
}

const float SoundManager::s_listenerBalance = 0.17f;
const float SoundManager::s_stealthDuckingDecibels = -12.0f;
const wchar_t *g_voiceCategoryNames[4] = {L"VOconversation", L"VOambient", L"VOambient_ss", L"VOnarration"};
SoundManager *SoundManager::s_instance;
