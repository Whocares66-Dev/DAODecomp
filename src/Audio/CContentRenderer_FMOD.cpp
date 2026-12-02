#ifndef WIN32
#define WIN32
#endif
#include <windows.h>
#include <fmod.hpp>
#include <fmod_event.hpp>
#include <math.h>
#include <new>

#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "EclipsePrivate/CContentBank_FMOD.h"
#include "EclipsePrivate/CContent_FMOD.h"
#include "EclipsePrivate/CMusicThemeContent_FMOD.h"
#include "EclipsePrivate/CategoryData.h"
#include "EclipsePrivate/ReverbChannelGroup.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector3.h"
#include "FMODFileHandle.h"
#include "ECMemory/Pools.h"
#include "ECResMan/ResMan.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/FileAccess.h"

// These VC8 container operations are called out of line in the executable.
template <> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;

template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &value);

template <>
EclipsePrivate::CategoryData *&std::map<ECBase::ECString, EclipsePrivate::CategoryData *>::operator[](
    const ECBase::ECString &key);

extern FMOD::System *g_fmodSystem;
FMOD::EventSystem *g_fmodEventSystem;
extern unsigned char g_fmodUp;
extern const unsigned char DAT_00AF0460;
extern const unsigned int DAT_00AF0444;
extern const unsigned int DAT_00AF0458;

int FUN_0090916c();
void *__cdecl GetReverbChannelGroup(unsigned int index);
void __cdecl ReleaseAudioCategoryTable();
bool __cdecl SetReverbChannelGroupPreset(int index, const ECBase::ECString &name, float unused, float time);
void __fastcall ReverbChannelGroup_UpdateFade(EclipsePrivate::ReverbChannelGroup *group, float dt);

namespace EclipsePrivate
{
ECBase::ECDynArray<ReverbChannelGroup *> g_reverbChannelGroups(0);
ReverbChannelGroup *g_nullReverbChannelGroup;

static __forceinline ReverbChannelGroup *&ReverbGroupAt(unsigned index)
{
    if (index < g_reverbChannelGroups.InlineSize())
    {
        return g_reverbChannelGroups.CheckedAt(index);
    }
    return g_nullReverbChannelGroup;
}

static __forceinline void ApplyCategory(CategoryData *cat, const float *gain, const float *volume, const float *pitch)
{
    if (gain && cat->duckVolume > *gain)
        cat->duckVolume = *gain;
    if (volume)
        cat->pitch = *volume;
    if (pitch && (float)fabs(cat->duckPitch) < (float)fabs(*pitch))
        cat->duckPitch = *pitch;
}
} // namespace EclipsePrivate

static __forceinline bool ShouldAppendNewline(ECBase::ECString *outText, unsigned lines)
{
    return outText->length() / 100 > lines;
}

static __forceinline bool FmodSucceeded(int result)
{
    return result == FMOD_OK;
}

// The linker folded this callback into an identical body (0x0052D6C0).
// FUNCTION: 0x0052D6C0
void *F_CALLBACK FMODMemoryAllocCallback(unsigned int size, FMOD_MEMORY_TYPE type)
{
    return ::operator new(size);
}

// FUNCTION: 0x005BDD40
EclipsePrivate::CContentRenderer *EclipsePrivate::CreateContentRenderer_FMOD()
{
    return new CContentRenderer_FMOD();
}

// FUNCTION: 0x005BE1E0
void *F_CALLBACK FMODMemoryReallocCallback(void *ptr, unsigned int size, FMOD_MEMORY_TYPE type)
{
    return ECMemory::ReallocateOrAllocate(ptr, size);
}

// FUNCTION: 0x005BE200
void F_CALLBACK FMODMemoryFreeCallback(void *ptr, FMOD_MEMORY_TYPE type)
{
    ::operator delete(ptr);
}

// FUNCTION: 0x005BE270
FMODFileHandle::~FMODFileHandle()
{
}

// FUNCTION: 0x005BE390
FMOD_RESULT F_CALLBACK FMODFileSeekCallback(void *handle, unsigned int pos, void *userdata)
{
    FMODFileHandle *h = (FMODFileHandle *)handle;
    if (h == 0)
    {
        return FMOD_ERR_INVALID_PARAM;
    }
    h->sem10.Wait(0xffffffff);
    if (h->file != 0)
    {
        unsigned long r = h->file->Seek(DAT_00AF0460, pos, 0);
        if (r >= (unsigned long)h->size0C)
        {
            h->sem10.Release(1);
            return FMOD_ERR_FILE_EOF;
        }
    }
    else
    {
        if (pos >= h->size0C)
        {
            h->sem10.Release(1);
            return FMOD_ERR_FILE_EOF;
        }
    }
    h->pos = pos;
    h->sem10.Release(1);
    return FMOD_OK;
}

// FUNCTION: 0x005BE410
EclipsePrivate::CContentRenderer_FMOD::CContentRenderer_FMOD()
{
    int zero = 0;
    g_fmodSystem = (FMOD::System *)zero;
    g_fmodEventSystem = (FMOD::EventSystem *)zero;
    categoryProject = (FMOD::EventProject *)zero;
    unk9C = (char)zero != 0;
    unk40 = -1;
}

// FUNCTION: 0x005BE4B0
EclipsePrivate::CContentBank *EclipsePrivate::CContentRenderer_FMOD::CreateContentBank()
{
    return new CContentBank_FMOD;
}

// FUNCTION: 0x005BE530
bool EclipsePrivate::CContentRenderer_FMOD::GetInitFlag()
{
    return unk9C;
}

// FUNCTION: 0x005BE540
bool EclipsePrivate::CContentRenderer_FMOD::GetSpeakerModeName(ECBase::ECString *outName)
{
    if (unk40 < 0)
    {
        return false;
    }
    switch (unk40)
    {
    case 0:
        outName->Assign(L"RAW");
        return true;
    case 1:
        outName->Assign(L"Mono");
        return true;
    case 2:
        outName->Assign(L"Stereo");
        return true;
    case 3:
        outName->Assign(L"Quad");
        return true;
    case 4:
        outName->Assign(L"Surround");
        return true;
    case 5:
        outName->Assign(L"5.1");
        return true;
    case 6:
        outName->Assign(L"7.1");
        return true;
    case 7:
        outName->Assign(L"ProLogic");
        return true;
    default:
        outName->Assign(L"Other");
        return true;
    }
}

// FUNCTION: 0x005BE630
void *EclipsePrivate::CContentRenderer_FMOD::GetOutputHandle()
{
    void *handle = 0;
    if (g_fmodSystem != 0)
    {
        g_fmodSystem->getOutputHandle(&handle);
    }
    return handle;
}

// FUNCTION: 0x005BE650
bool EclipsePrivate::CContentRenderer_FMOD::StopEvent(void *eventArg)
{
    FMOD::Event *event = static_cast<FMOD::Event *>(eventArg);
    if (event != 0)
    {
        if (GetCurrentThreadId() == s_initThreadId)
        {
            int fadeOutMs = 400;
            event->setPropertyByIndex(FMOD_EVENTPROPERTY_FADEOUT, &fadeOutMs, true);
            return event->stop() == FMOD_OK;
        }
    }
    return false;
}

// FUNCTION: 0x005BE740
bool EclipsePrivate::CContentRenderer_FMOD::GetCPUUsage(float *dsp, float *stream, float *update, float *total)
{
    if (g_fmodSystem != 0)
    {
        if (g_fmodSystem->getCPUUsage(dsp, stream, update, total) == FMOD_OK)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x005BE780
int EclipsePrivate::CContentRenderer_FMOD::GetMemoryStats()
{
    return FUN_0090916c();
}

// FUNCTION: 0x005BE790
void EclipsePrivate::CContentRenderer_FMOD::SetListenerPosition(const float *position)
{
    __m128 v = _mm_load_ps(position);
    _mm_store_ps((float *)&this->listenerPosition, v);
    if (g_fmodUp != 0 && g_fmodEventSystem != 0)
    {
        FMOD_VECTOR p;
        p.x = position[0];
        p.y = position[1];
        p.z = position[2];
        g_fmodEventSystem->set3DListenerAttributes(0, &p, 0, 0, 0);
    }
}

// FUNCTION: 0x005BE7F0
void EclipsePrivate::CContentRenderer_FMOD::SetListenerOrientation(const float *forwardXYZ, const float *upXYZ)
{
    const Vector3 *forward = reinterpret_cast<const Vector3 *>(forwardXYZ);
    const Vector3 *up = reinterpret_cast<const Vector3 *>(upXYZ);
    struct Locals
    {
        Math::Vector4f forward;
        float padding;
        FMOD_VECTOR fmodForward;
        Math::Vector4f up;
    } locals;
    Math::Vector4f &forwardVector = locals.forward;
    Math::Vector4f &upVector = locals.up;
    FMOD_VECTOR &fmodForward = locals.fmodForward;
    float dot = forward->y * up->y + forward->x * up->x + forward->z * up->z;
    if (!(dot > 0.001f) && !(dot < -0.001f))
    {
        Vector3::Normalized(reinterpret_cast<Vector3 *>(&forwardVector), forward);
        Vector3::Normalized(reinterpret_cast<Vector3 *>(&upVector), up);
        listenerUp.v = upVector.v;
        listenerForward.v = forwardVector.v;
        if (g_fmodUp)
        {
            fmodForward.x = forwardVector.x;
            fmodForward.y = forwardVector.y;
            fmodForward.z = forwardVector.z;
            forwardVector.x = upVector.x;
            forwardVector.y = upVector.y;
            forwardVector.z = upVector.z;
            FMOD::EventSystem *sys = g_fmodEventSystem;
            if (sys != 0)
            {
                sys->set3DListenerAttributes(0, 0, 0, &fmodForward, reinterpret_cast<FMOD_VECTOR *>(&forwardVector));
            }
        }
    }
}

// FUNCTION: 0x005BF000
FMOD_RESULT F_CALLBACK FMODEventCallback(FMOD_EVENT *event, FMOD_EVENT_CALLBACKTYPE type, void *param1, void *param2,
                                         void *userdata)
{
    EclipsePrivate::CContent_FMOD *content = (EclipsePrivate::CContent_FMOD *)userdata;
    if (content != 0 && type == FMOD_EVENT_CALLBACKTYPE_SOUNDDEF_SELECTINDEX)
    {
        int index = -1;
        ECBase::ECString name;
        content->GetSoundDefIndex(&index, name);
        *(int *)param2 = index;
    }
    return FMOD_OK;
}

// FUNCTION: 0x005C0260
void *EclipsePrivate::CContentRenderer_FMOD::CreateContent()
{
    return new CContent_FMOD();
}

// FUNCTION: 0x005C0310
bool EclipsePrivate::CContentRenderer_FMOD::GetWaveBankDebugText(ECBase::ECString *outText, bool streamsOnly)
{
    if (g_fmodEventSystem == 0)
    {
        return false;
    }
    int total = 0;
    ECBase::ECString line;
    FMOD_EVENT_SYSTEMINFO list;
    memset(&list, 0, sizeof(list));
    FMOD_EVENT_WAVEBANKINFO buffer[0x50];
    list.wavebankinfo = buffer;
    list.maxwavebanks = 0x50;
    if (FmodSucceeded(g_fmodEventSystem->getInfo(&list)))
    {
        if (list.maxwavebanks > 0x50)
        {
            list.maxwavebanks = 0x50;
        }
        int lines = 0;
        int idx = 0;
        if (list.maxwavebanks > 0)
        {
            int off = 0;
            do
            {
                FMOD_EVENT_WAVEBANKINFO *e = (FMOD_EVENT_WAVEBANKINFO *)((char *)list.wavebankinfo + off);
                if (!streamsOnly)
                {
                    int kb = (e->samplememory + e->streammemory) >> 10;
                    if (kb > 0)
                    {
                        ECBase::ECString::Format(&line, L"'%hs.fsb' mem=%dKB, ", e, kb);
                        outText->append(line);
                        if (ShouldAppendNewline(outText, lines))
                        {
                            outText->append(L"\n");
                            ++lines;
                        }
                    }
                }
                total += e->streamsinuse;
                idx++;
                off += sizeof(FMOD_EVENT_WAVEBANKINFO);
            } while (idx < list.maxwavebanks);
        }
        outText->append("\nActive streams = ");
        outText->append((long)total);
        return true;
    }
    return false;
}

// FUNCTION: 0x005C1070
FMOD_RESULT F_CALLBACK FMODFileOpenCallback(const char *name, int unicode, unsigned int *filesize, void **handle,
                                            void **userdata)
{
    if (name != 0)
    {
        FMODFileHandle *h = new FMODFileHandle();
        h->file = 0;
        h->pos = 0;
        ECBase::ECString wname(name);
        ECResMan::Manager()->ResolveFilePath(&wname);
        ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(wname);
        h->file = new ECFileAccess::FileAccess(path, DAT_00AF0444, DAT_00AF0458, 2);
        if (h->file->handle == INVALID_HANDLE_VALUE)
        {
            delete h->file;
            h->file = 0;
            delete h;
        }
        else
        {
            *handle = h;
            unsigned int size = h->file->Size();
            *filesize = size;
            h->size0C = size;
            *userdata = (void *)0xdeafbeef;
            return FMOD_OK;
        }
    }
    return FMOD_ERR_FILE_NOTFOUND;
}

// FUNCTION: 0x005C17A0
bool EclipsePrivate::CContentRenderer_FMOD::GetReverbDebugText(void *out)
{
    for (unsigned i = 1; i < g_reverbChannelGroups.InlineSize(); ++i)
    {
        ECBase::ECString sys;
        ReverbChannelGroup **p =
            i < g_reverbChannelGroups.InlineSize() ? &g_reverbChannelGroups.RawFirst()[i] : &g_nullReverbChannelGroup;
        ECBase::ECString::Format((void *)&sys, L"<%s>SYS, ", (*p)->GetName().c_str());
        ((ECBase::ECString *)out)->append(sys);
    }
    return true;
}

// FUNCTION: 0x005C19A0
void EclipsePrivate::CContentRenderer_FMOD::Update(float dt)
{
    if (g_fmodUp != 0)
    {
        unsigned i = 0;
        unsigned count = g_reverbChannelGroups.InlineSize();
        for (i = 0; i < count; ++i)
        {
            if (ReverbGroupAt(i) != 0)
            {
                ReverbChannelGroup *&slot = ReverbGroupAt(i);
                ReverbChannelGroup_UpdateFade(slot, dt);
            }
        }
        FMOD::EventSystem *ev = g_fmodEventSystem;
        if (ev != 0)
        {
            ev->update();
        }
    }
}

// FUNCTION: 0x005C1A70
bool EclipsePrivate::CContentRenderer_FMOD::SetCategoryPaused(const ECBase::ECString &categoryName, bool paused)
{
    FMOD::EventCategory *category;
    ECBase::PoolCharString name = categoryName.ToNarrow();
    const char *s = name.c_str();
    FMOD::EventSystem *sys = g_fmodEventSystem;
    FMOD_RESULT r = sys->getCategory(s, &category);
    if (r == FMOD_OK)
    {
        bool ok = category->setPaused(paused) == FMOD_OK;
        return ok;
    }
    return false;
}

// FUNCTION: 0x005C1BC0
void EclipsePrivate::CContentRenderer_FMOD::Pause()
{
    if (g_fmodUp != 0)
    {
        FMOD::ChannelGroup **group = (FMOD::ChannelGroup **)GetReverbChannelGroup(0);
        if (group != 0 && *group != 0)
        {
            (*group)->setPaused(true);
        }
    }
}

// FUNCTION: 0x005C1BF0
void EclipsePrivate::CContentRenderer_FMOD::Resume()
{
    if (g_fmodUp != 0)
    {
        FMOD::ChannelGroup **group = (FMOD::ChannelGroup **)GetReverbChannelGroup(0);
        if (group != 0 && *group != 0)
        {
            (*group)->setPaused(false);
        }
    }
}

// FUNCTION: 0x005C3130
void EclipsePrivate::CContentRenderer_FMOD::GetCategoryDebugText(void *output)
{
    ECBase::ECString *out = static_cast<ECBase::ECString *>(output);
    WStringMap<CategoryData *>::Iterator iter;
    g_audioCategoryTable.Begin(iter);
    while (iter.valid)
    {
        CategoryData *category = g_audioCategoryTable.Value(iter);
        ECBase::ECString line;
        const wchar_t *name = (iter.valid ? iter.it->first : g_audioCategoryTable.name).c_str();
        ECBase::ECString::Format(&line, L" Category: %s, vol = %2.2f, duckvol = %2.2f, duckPitch = %2.2f\n", name,
                                 category->volume, category->duckVolume, category->duckPitch);
        out->append(line);
        g_audioCategoryTable.Next(iter);
    }
}

#pragma inline_depth(0)
// FUNCTION: 0x005C35F0
bool EclipsePrivate::CContentRenderer_FMOD::SetReverb(void *nameWString, float unused, float time)
{
    const ECBase::ECString &name = *(const ECBase::ECString *)nameWString;
    if (g_reverbChannelGroups.InlineSize() >= 2)
    {
        ReverbChannelGroup *primary = ReverbGroupAt(1);
        ECBase::ECString previous = primary->GetName();
        if (SetReverbChannelGroupPreset(1, name, unused, time))
        {
            unsigned channel = 2;
            for (int i = 1; i < 3; ++i, ++channel)
            {
                ReverbChannelGroup *group = ReverbGroupAt(channel);
                ECBase::ECString current = group->GetName();
                if (((ECBase::ECString &)current) == name)
                {
                    int j = 0;
                    ECBase::ECString *preset = names;
                    bool found = false;
                    for (; j < 3; ++j, ++preset)
                    {
                        if (*preset == (const ECBase::ECString &)previous)
                        {
                            found = true;
                            break;
                        }
                    }
                    if (!found)
                    {
                        preset = names;
                        int nextChannel = 2;
                        for (int j = 0; j < 3; ++j, ++preset)
                        {
                            if (!(*preset == name))
                            {
                                SetReverbChannelGroupPreset(nextChannel, *preset, unused, time);
                                ++nextChannel;
                                if (nextChannel > 3)
                                    break;
                            }
                        }
                    }
                    else
                    {
                        SetReverbChannelGroupPreset(i + 1, (const ECBase::ECString &)previous, 0.0f, -1.0f);
                    }
                    return true;
                }
            }
            return true;
        }
    }
    return false;
}
#pragma inline_depth()

// FUNCTION: 0x005C37F0
void EclipsePrivate::CContentRenderer_FMOD::SetReverbPresets(void *namesArg)
{
    ECBase::ECDynArray<ECBase::ECString> &presets = *static_cast<ECBase::ECDynArray<ECBase::ECString> *>(namesArg);
    for (unsigned i = 0; i < 3; ++i)
    {
        ECBase::ECString name;
        if (presets.size() > i)
        {
            name = presets[i];
        }
        names[i] = name;
        SetReverbChannelGroupPreset(i + 1, name, 0.0f, 0.0f);
    }
}

namespace EclipsePrivate
{

// FUNCTION: 0x005C3A80
bool CContentRenderer_FMOD::SetCategory(const ECBase::ECString &name, const float *gain, const float *volume,
                                        const float *pitch)
{
    if (name.empty())
    {
        WStringMap<CategoryData *>::Iterator cur;
        g_audioCategoryTable.Begin(cur);
        while (cur.valid)
        {
            CategoryData *cat = g_audioCategoryTable.Value(cur);
            if (gain)
                cat->duckVolume = *gain;
            if (volume)
                cat->pitch = *volume;
            if (pitch)
                cat->duckPitch = *pitch;
            g_audioCategoryTable.Next(cur);
        }
        return true;
    }
    // assigned, not initialised: the second lookup's result is copied out of its
    // temporary into registers (the first lookup's result is not used; the exe
    // makes both calls)
    WStringMap<CategoryData *>::FindResult result;
    g_audioCategoryTable.Find(name);
    result = g_audioCategoryTable.Find(name);
    if (result.found)
    {
        CategoryData *cat = result.it->second;
        ApplyCategory(cat, gain, volume, pitch);
        if (cat->children)
        {
            WStringMap<CategoryData *>::Iterator child;
            cat->children->Begin(child);
            while (child.valid)
            {
                ApplyCategory(cat->children->Value(child), gain, volume, pitch);
                cat->children->Next(child);
            }
        }
        return true;
    }
    return false;
}
} // namespace EclipsePrivate

// FUNCTION: 0x005C4260
bool EclipsePrivate::CContentRenderer_FMOD::GetProjectEventNames(void *projectName, void *out)
{
    const ECBase::ECString *project = static_cast<const ECBase::ECString *>(projectName);
    std::vector<ECBase::ECString> *names = static_cast<std::vector<ECBase::ECString> *>(out);
    FMOD::EventSystem *es = g_fmodEventSystem;
    if (es == 0)
        return false;
    {
        ECBase::PoolCharString s = project->ToNarrow();
        FMOD::EventProject *proj;
        FMOD_RESULT result = es->getProject(s.c_str(), &proj);
        if (result != FMOD_OK)
            return false;
        int n = 0;
        if (proj->getNumEvents(&n) == FMOD_OK)
        {
            for (int i = 0; i < n; i++)
            {
                FMOD::Event *ev = 0;
                if (proj->getEventByProjectID(i, FMOD_EVENT_INFOONLY, &ev) != FMOD_OK)
                    continue;
                char *name = 0;
                if (ev->getInfo(0, &name, 0) != FMOD_OK)
                    continue;
                ECBase::ECString full(name);
                FMOD::EventGroup *parent = 0;
                result = ev->getParentGroup(&parent);
                if (result != FMOD_OK)
                    return false;
                while (parent != 0)
                {
                    result = parent->getInfo(0, &name);
                    if (result != FMOD_OK)
                        return false;
                    full = ECBase::ECString(name) + L"/" + full;
                    parent->getParentGroup(&parent);
                }
                if (proj->getInfo(0, &name) == FMOD_OK)
                {
                    full = ECBase::ECString(name) + L"/" + full;
                    names->push_back(full);
                }
            }
        }
        return true;
    }
}

// FUNCTION: 0x005C45C0
bool EclipsePrivate::CContentRenderer_FMOD::GetReverbPresetNames(std::vector<ECBase::ECString> *out)
{
    int i;
    FMOD_REVERB_PROPERTIES buf;
    char *name;
    FMOD::EventSystem *sys = g_fmodEventSystem;
    if (sys != 0)
    {
        bool done = false;
        i = 0;
        while (!done)
        {
            FMOD_RESULT r = sys->getReverbPresetByIndex(i, &buf, &name);
            if (r != FMOD_OK)
            {
                done = true;
            }
            else
            {
                out->push_back(name);
                ++i;
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x005C4910
EclipsePrivate::CMusicThemeContent_FMOD *EclipsePrivate::CContentRenderer_FMOD::CreateMusicThemeContent()
{
    return new CMusicThemeContent_FMOD();
}

// FUNCTION: 0x005C4980
EclipsePrivate::CategoryData *EclipsePrivate::CContentRenderer_FMOD::AddCategory(FMOD::EventCategory *node)
{
    int status = 0;
    char *name;
    if (node && (status = node->getInfo(0, &name)) == FMOD_OK)
    {
        float volume = 1.0f;
        node->getVolume(&volume);
        CategoryData *cat = new CategoryData;
        cat->duckVolume = 1.0f;
        cat->volume = volume;
        cat->pitch = 1.0f;
        cat->duckPitch = 0.0f;
        cat->name = name;
        cat->children = 0;
        g_audioCategoryTable.map[cat->name] = cat;
        int count = status;
        node->getNumCategories(&count);
        int i = 0;
        if (count > status)
        {
            do
            {
                FMOD::EventCategory *child;
                if ((status = node->getCategoryByIndex(i, &child)) != FMOD_OK)
                {
                    if (++i < count)
                    {
                        continue;
                    }
                    break;
                }
                else
                {
                    CategoryData *childCategory = AddCategory(child);
                    CategoryData *value = childCategory;
                    if (childCategory)
                    {
                        if (!cat->children)
                        {
                            cat->children = new WStringMap<CategoryData *>(0);
                        }
                        cat->children->Insert(childCategory->name, value);
                    }
                }
                if (++i >= count)
                {
                    break;
                }
            } while (true);
        }
        return cat;
    }
    return 0;
}

// FUNCTION: 0x005C5280
bool EclipsePrivate::CContentRenderer_FMOD::LoadAudioCategories()
{
    FMOD_RESULT result = g_fmodEventSystem->load("audio_categories.fev", 0, &categoryProject);
    if (categoryProject != 0 && result == FMOD_OK)
    {
        int count = result;
        if (g_fmodEventSystem->getNumCategories(&count) == FMOD_OK)
        {
            for (int i = 0; i < count; ++i)
            {
                FMOD::EventCategory *category;
                if (g_fmodEventSystem->getCategoryByIndex(i, &category) == FMOD_OK)
                {
                    AddCategory(category);
                }
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x005C5310
void __cdecl ReleaseAudioCategoryTable()
{
    WStringMap<EclipsePrivate::CategoryData *>::Iterator cur;
    g_audioCategoryTable.Begin(cur);
    while (cur.valid)
    {
        EclipsePrivate::CategoryData *category =
            const_cast<EclipsePrivate::CategoryData *>(g_audioCategoryTable.Value(cur));
        if (category->children != 0)
        {
            delete category->children;
            category->children = 0;
        }
        g_audioCategoryTable.Next(cur);
    }
    g_audioCategoryTable.ClearAndDeleteValues();
}

// FUNCTION: 0x005C53E0
void EclipsePrivate::CContentRenderer_FMOD::Shutdown()
{
    ReleaseAudioCategoryTable();
    if (g_fmodEventSystem != 0)
    {
        FMOD::EventProject *project = categoryProject;
        if (project != 0)
        {
            project->release();
            categoryProject = 0;
        }
        g_fmodEventSystem->release();
        g_fmodEventSystem = 0;
    }
}

// FUNCTION: 0x005C5430
EclipsePrivate::CContentRenderer_FMOD::~CContentRenderer_FMOD()
{
    Shutdown();
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void *EclipsePrivate::CContentRenderer::CreateContent()
{
    return 0;
}

EclipsePrivate::CContentBank *EclipsePrivate::CContentRenderer::CreateContentBank()
{
    return 0;
}

EclipsePrivate::CMusicThemeContent_FMOD *EclipsePrivate::CContentRenderer::CreateMusicThemeContent()
{
    return 0;
}

int EclipsePrivate::CContentRenderer::GetMemoryStats()
{
    return 0;
}

bool EclipsePrivate::CContentRenderer::GetCPUUsage(float *, float *, float *, float *)
{
    return false;
}

void EclipsePrivate::CContentRenderer::GetCategoryDebugText(void *)
{
}

bool EclipsePrivate::CContentRenderer::GetInitFlag()
{
    return false;
}

void *EclipsePrivate::CContentRenderer::GetOutputHandle()
{
    return 0;
}

bool EclipsePrivate::CContentRenderer::GetProjectEventNames(void *, void *)
{
    return false;
}

bool EclipsePrivate::CContentRenderer::GetReverbDebugText(void *)
{
    return false;
}

bool EclipsePrivate::CContentRenderer::GetReverbPresetNames(
    std::vector<ECBase::ECString, std::allocator<ECBase::ECString> > *)
{
    return false;
}

bool EclipsePrivate::CContentRenderer::GetSpeakerModeName(ECBase::ECString *)
{
    return false;
}

bool EclipsePrivate::CContentRenderer::GetWaveBankDebugText(ECBase::ECString *, bool)
{
    return false;
}

bool EclipsePrivate::CContentRenderer::Init(Settings *, bool, void *)
{
    return false;
}

void EclipsePrivate::CContentRenderer::Pause()
{
}

void EclipsePrivate::CContentRenderer::Resume()
{
}

bool EclipsePrivate::CContentRenderer::SetCategory(ECBase::ECString const &, float const *, float const *,
                                                   float const *)
{
    return false;
}

bool EclipsePrivate::CContentRenderer::SetCategoryPaused(ECBase::ECString const &, bool)
{
    return false;
}

bool EclipsePrivate::CContentRenderer::SetReverb(void *, float, float)
{
    return false;
}

void EclipsePrivate::CContentRenderer::SetReverbPresets(void *)
{
}

bool EclipsePrivate::CContentRenderer::StopEvent(void *)
{
    return false;
}

void EclipsePrivate::CContentRenderer::Update(float)
{
}
unsigned long EclipsePrivate::CContentRenderer_FMOD::s_initThreadId;
