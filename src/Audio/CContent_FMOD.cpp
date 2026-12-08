// The original translation unit of the object 0x005BE1C0..0x005C5A60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AudioPCH.h"
#include "Math/MathEpsilon.h"
#ifndef WIN32
#define WIN32
#endif
#include <limits>

#pragma intrinsic(_ReadWriteBarrier)

#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "EclipsePrivate/CContentBank_FMOD.h"
#include "EclipsePrivate/CContent_FMOD.h"
#include "EclipsePrivate/CMusicThemeContent_FMOD.h"
#include "EclipsePrivate/CategoryData.h"
#include "EclipsePrivate/ReverbChannelGroup.h"
#include "FMODFileHandle.h"
#include "ECMemory/Pools.h"
#include "ECFileAccess/FileAccess.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "Settings.h"
#include "GUI/GUIPaperdoll.h"
#include "GraphicsStructures/SpeedTreeForest.h"
namespace EclipsePrivate { class CContent; }
namespace FMOD { class Event; }
#include <vector>

extern FMOD::System *g_fmodSystem;

template <class T> T &WStringMap<T>::GetFoundValue(const FindResult &result)
{
    return result.found ? result.it->second : defaultValue;
}

FMOD::EventSystem *g_fmodEventSystem;

unsigned char g_fmodUp;

unsigned long EclipsePrivate::CContentRenderer_FMOD::s_initThreadId;

extern const unsigned char DAT_00AF0460;

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

// File-scope math constant in .rdata (0x00AFF1C4) preceding g_reverbDefaultFadeSeconds (0x00AFF1C8).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kCContentFmodEpsilon = 0.000001f; // 0x00AFF1C4

extern const float g_reverbDefaultFadeSeconds = 0.33f;

extern ECBase::ECString g_emptyString;

void *__cdecl GetReverbChannelGroup(unsigned int index);

void __cdecl ReleaseAudioCategoryTable();

bool __cdecl SetReverbChannelGroupPreset(int index, const ECBase::ECString &name, float unused, float time);

float DAT_00c32560 = std::numeric_limits<float>::infinity();

double DAT_00c32548 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x005BE190 EclipsePrivate::CMusicThemeContent::~CMusicThemeContent

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool EclipsePrivate::CMusicThemeContent::SetTrack(ECBase::ECString *, bool, bool)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool EclipsePrivate::CMusicThemeContent::GetReturnToMainOnEnd()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool EclipsePrivate::CMusicThemeContent::HasTrackEnded()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EclipsePrivate::CMusicThemeContent::Update(float, bool)
{
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool EclipsePrivate::CMusicThemeContent::GetCurrentTrackName(ECBase::ECString *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool EclipsePrivate::CMusicThemeContent::IsPlaying(bool)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool EclipsePrivate::CMusicThemeContent::SetMusicState(float)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EclipsePrivate::CMusicThemeContent::GetDebugText(ECBase::ECString *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EclipsePrivate::CMusicThemeContent::SetPaused(bool)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EclipsePrivate::CMusicThemeContent::SetVolume(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EclipsePrivate::CMusicThemeContent::Stop(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EclipsePrivate::CMusicThemeContent::Restart()
{
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool EclipsePrivate::CMusicThemeContent::SetTheme(ECBase::ECString const &, int)
{
    return 0;
}

// FUNCTION: 0x00ACFF60 `dynamic initializer for 'DAT_00c32560''
// FUNCTION: 0x00ACFF70 `dynamic initializer for 'DAT_00c32548''

namespace EclipsePrivate
{
// FUNCTION: 0x00ACFF80 EclipsePrivate::`dynamic initializer for 'g_reverbChannelGroups''
// FUNCTION: 0x00AD6290 EclipsePrivate::`dynamic atexit destructor for 'g_reverbChannelGroups''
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

static inline bool ShouldAppendNewline(ECBase::ECString *outText, unsigned lines)
{
    return outText->length() / 100 > lines;
}

static inline bool FmodSucceeded(int result)
{
    return result == FMOD_OK;
}

void __cdecl operator delete(void *) throw();

FMOD_RESULT F_CALLBACK FMODEventCallback(FMOD_EVENT *event, FMOD_EVENT_CALLBACKTYPE type, void *param1, void *param2,
                                         void *userdata);

bool GetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int *posMs);

bool SetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int ms);

inline bool FmodReady()
{
    return g_fmodEventSystem != 0 && g_fmodUp != 0;
}

bool __cdecl GetChannelGroupSoundLengthMs(FMOD::ChannelGroup *channelGroup, unsigned int *outLengthMs);

void *__cdecl memset(void *dst, int value, unsigned int count);

bool __cdecl FindReverbChannelGroupIndex(const ECBase::ECString &name, unsigned int *index);

extern "C" void _ReadWriteBarrier();

// From src/Audio/0x005BE2D0_FMODFileReadCallback.cpp
extern "C" void *memcpy(void *dst, const void *src, unsigned int count);

// These VC8 instantiations are called out of line in the executable (the array
// at +0x14C is an ECDynArray<void*>).
template std::vector<void *>::vector(std::vector<void *>::size_type);

extern template void std::vector<void *>::push_back(void *const &);

inline void Normalize(ECBase::ECString &path, const ECBase::ECString &from, const ECBase::ECString &to)
{
    path.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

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

typedef EclipsePrivate::CMusicThemeContent_FMOD MusicThemeLayoutClass;

typedef char StdOffset0_unk04[offsetof(MusicThemeLayoutClass, projectPath) == 0x4 ? 1 : -1];

typedef char StdOffset0_unk20[offsetof(MusicThemeLayoutClass, eventProject) == 0x20 ? 1 : -1];

typedef char StdOffset0_unk24[offsetof(MusicThemeLayoutClass, themeGroup) == 0x24 ? 1 : -1];

typedef char StdOffset0_unk28[offsetof(MusicThemeLayoutClass, stingerGroup) == 0x28 ? 1 : -1];

typedef char StdOffset0_unk2C[offsetof(MusicThemeLayoutClass, mainEvent) == 0x2C ? 1 : -1];

typedef char StdOffset0_unk30[offsetof(MusicThemeLayoutClass, combatEvent) == 0x30 ? 1 : -1];

typedef char StdOffset0_unk34[offsetof(MusicThemeLayoutClass, deathEvent) == 0x34 ? 1 : -1];

typedef char StdOffset0_unk38[offsetof(MusicThemeLayoutClass, stingerEvent) == 0x38 ? 1 : -1];

typedef char StdOffset0_unk3C[offsetof(MusicThemeLayoutClass, fromMainStinger) == 0x3C ? 1 : -1];

typedef char StdOffset0_unk40[offsetof(MusicThemeLayoutClass, toMainStinger) == 0x40 ? 1 : -1];

typedef char StdOffset0_unk44[offsetof(MusicThemeLayoutClass, currentEvent) == 0x44 ? 1 : -1];

typedef char StdOffset0_unk48[offsetof(MusicThemeLayoutClass, previousEvent) == 0x48 ? 1 : -1];

typedef char StdOffset0_unk4C[offsetof(MusicThemeLayoutClass, fevProjectName) == 0x4C ? 1 : -1];

typedef char StdOffset0_unk68[offsetof(MusicThemeLayoutClass, themeGroupName) == 0x68 ? 1 : -1];

typedef char StdOffset0_unk84[offsetof(MusicThemeLayoutClass, previousTrack) == 0x84 ? 1 : -1];

typedef char StdOffset0_unkA0[offsetof(MusicThemeLayoutClass, currentTrack) == 0xA0 ? 1 : -1];

typedef char StdOffset0_unkBC[offsetof(MusicThemeLayoutClass, currentTheme) == 0xBC ? 1 : -1];

typedef char StdOffset0_unkD8[offsetof(MusicThemeLayoutClass, pendingTrack) == 0xD8 ? 1 : -1];

typedef char StdOffset0_unkF4[offsetof(MusicThemeLayoutClass, pendingTheme) == 0xF4 ? 1 : -1];

typedef char StdOffset0_unk110[offsetof(MusicThemeLayoutClass, duckVolume) == 0x110 ? 1 : -1];

typedef char StdOffset0_unk114[offsetof(MusicThemeLayoutClass, musicVolume) == 0x114 ? 1 : -1];

typedef char StdOffset0_unk118[offsetof(MusicThemeLayoutClass, duckPitch) == 0x118 ? 1 : -1];

typedef char StdOffset0_unk11C[offsetof(MusicThemeLayoutClass, musicPitch) == 0x11C ? 1 : -1];

typedef char StdOffset0_unk120[offsetof(MusicThemeLayoutClass, themeDelay) == 0x120 ? 1 : -1];

typedef char StdOffset0_unk124[offsetof(MusicThemeLayoutClass, musicStateValue) == 0x124 ? 1 : -1];

typedef char StdOffset0_unk128[offsetof(MusicThemeLayoutClass, playState) == 0x128 ? 1 : -1];

typedef char StdOffset0_pad_012C[offsetof(MusicThemeLayoutClass, pad_012C) == 0x12C ? 1 : -1];

typedef char StdOffset0_unk138[offsetof(MusicThemeLayoutClass, fadeInProgress) == 0x138 ? 1 : -1];

typedef char StdOffset0_unk13C[offsetof(MusicThemeLayoutClass, fadeInMs) == 0x13C ? 1 : -1];

typedef char StdOffset0_unk140[offsetof(MusicThemeLayoutClass, combatFadeInMs) == 0x140 ? 1 : -1];

typedef char StdOffset0_unk144[offsetof(MusicThemeLayoutClass, mainFadeInMs) == 0x144 ? 1 : -1];

typedef char StdOffset0_unk148[offsetof(MusicThemeLayoutClass, switchPositionMs) == 0x148 ? 1 : -1];

typedef char StdOffset0_unk14C[offsetof(MusicThemeLayoutClass, syncPointTimes) == 0x14C ? 1 : -1];

typedef char StdOffset0_unk15C[offsetof(MusicThemeLayoutClass, returnToMainOnEnd) == 0x15C ? 1 : -1];

typedef char StdOffset0_unk15D[offsetof(MusicThemeLayoutClass, pendingReturnToMainOnEnd) == 0x15D ? 1 : -1];

} // namespace

static void LogMusicWarning(const ECBase::ECString &)
{
}

inline Resources::~Resources()
{
    Release();
}

namespace EclipsePrivate
{
// FUNCTION: 0x005BE1C0
ECBase::ECString ReverbChannelGroup::GetName()
{
    return name;
}

} // namespace EclipsePrivate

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

// FUNCTION: 0x005BE210
FMODFileHandle::FMODFileHandle() : sem10(1, 1)
{
}

// FUNCTION: 0x005BE270
FMODFileHandle::~FMODFileHandle()
{
}

// FUNCTION: 0x005BE2D0
FMOD_RESULT F_CALLBACK FMODFileReadCallback(void *handle, void *buf, unsigned int count, unsigned int *read,
                                            void *userdata)
{
    FMODFileHandle *s = static_cast<FMODFileHandle *>(handle);
    if (s == 0)
        return FMOD_ERR_INVALID_PARAM;
    if (read != 0)
    {
        s->sem10.Wait(0xffffffff);
        unsigned int avail;
        if (s->pos < s->size0C)
            avail = s->size0C - s->pos;
        else
            avail = 0;
        if (s->file != 0)
        {
            unsigned int n = avail;
            if (count <= avail)
                n = count;
            *read = s->file->Read(buf, n, 1);
        }
        else
        {
            unsigned int n = count;
            if (count > avail)
                n = avail;
            *read = n;
            if (avail == 0)
            {
                s->sem10.Release(1);
                return FMOD_ERR_FILE_EOF;
            }
            memcpy(buf, (char *)s->resource.Data() + s->pos, n);
        }
        s->pos += *read;
        if (*read < count)
        {
            s->sem10.Release(1);
            return FMOD_ERR_FILE_EOF;
        }
        s->sem10.Release(1);
    }
    return FMOD_OK;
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
bool EclipsePrivate::CContentRenderer_FMOD::StopEvent(FMOD::Event *eventArg)
{
    FMOD::Event *event = eventArg;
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
void EclipsePrivate::CContentRenderer_FMOD::GetMemoryStats(int *current, int *maximum)
{
    FMOD_Memory_GetStats(current, maximum);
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

struct ListenerOrientationLocals
{
    Math::Vector4f forward;
    float padding;
    FMOD_VECTOR fmodForward;
    Math::Vector4f up;
    ListenerOrientationLocals()
    {
    }
};

// FUNCTION: 0x005BE7F0
void EclipsePrivate::CContentRenderer_FMOD::SetListenerOrientation(const float *forwardXYZ, const float *upXYZ)
{
    const Math::Vector4f *forward = reinterpret_cast<const Math::Vector4f *>(forwardXYZ);
    const Math::Vector4f *up = reinterpret_cast<const Math::Vector4f *>(upXYZ);
    ListenerOrientationLocals locals;
    Math::Vector4f &forwardVector = locals.forward;
    Math::Vector4f &upVector = locals.up;
    FMOD_VECTOR &fmodForward = locals.fmodForward;
    float dot = forward->y * up->y + forward->x * up->x + forward->z * up->z;
    if (!(dot > 0.001f) && !(dot < -0.001f))
    {
        Vector3::Normalized(&forwardVector, forward);
        Vector3::Normalized(&upVector, up);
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

// From src/Audio/0x005BE8E0_EclipsePrivate_CContent_FMOD_GetEventProperties.cpp
// FUNCTION: 0x005BE8E0
bool EclipsePrivate::CContent_FMOD::GetEventProperties(EventProperties *out, bool flag)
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
                    event->getPropertyByIndex(0, &out->name, flag);
                    break;
                case 1:
                    event->getPropertyByIndex(1, &out->volume, flag);
                    break;
                default:
                    break;
                case 3:
                    event->getPropertyByIndex(3, &out->pitch, flag);
                    break;
                case 0xb:
                    event->getPropertyByIndex(0xb, &out->priority, flag);
                    break;
                case 0xc:
                    event->getPropertyByIndex(0xc, &out->maxPlaybacks, false);
                    break;
                case 0xe: {
                    int la;
                    out->is3D = 0;
                    event->getPropertyByIndex(0xe, &la, flag);
                    if (la & 0x10)
                    {
                        out->is3D = 1;
                    }
                    break;
                }
                case 0x10: {
                    unsigned int lb;
                    out->minDistance = -1.0f;
                    out->maxDistance = -1.0f;
                    event->getPropertyByIndex(0x10, &lb, flag);
                    if ((lb & 0x100000) != 0)
                    {
                        out->rolloff = 1;
                    }
                    else
                    {
                        out->rolloff = ~(lb >> 0x14) & 2;
                    }
                    event->getPropertyByIndex(0x11, &out->minDistance, flag);
                    event->getPropertyByIndex(0x12, &out->maxDistance, flag);
                    break;
                }
                case 0x13:
                    out->headRelative = 0;
                    event->getPropertyByIndex(0x13, &lc, flag);
                    if (lc == 0x40000)
                    {
                        out->headRelative = 1;
                    }
                    break;
                case 0x14:
                    event->getPropertyByIndex(0x14, &out->coneInsideAngle, flag);
                    break;
                case 0x15:
                    event->getPropertyByIndex(0x15, &out->coneOutsideAngle, flag);
                    break;
                case 0x16:
                    event->getPropertyByIndex(0x16, &out->coneOutsideVolume, flag);
                    break;
                case 0x19:
                    event->getPropertyByIndex(0x19, &out->dopplerScale, flag);
                    break;
                case 0x24:
                    event->getPropertyByIndex(0x24, &out->fadeInMs, flag);
                    break;
                case 0x25:
                    event->getPropertyByIndex(0x25, &out->fadeOutMs, flag);
                    break;
                case 0x22:
                    event->getPropertyByIndex(0x22, &out->reverbWetLevel, flag);
                    break;
                case 0x26:
                    event->getPropertyByIndex(0x26, &out->reverbDryLevel, flag);
                    break;
                case 0x2b:
                    event->getPropertyByIndex(0x2b, &out->positionRandomization, flag);
                    break;
                case 0x1b:
                    event->getPropertyByIndex(0x1b, &out->panLevel, flag);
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
bool EclipsePrivate::CContent_FMOD::SetEventProperties(const EventProperties *a)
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
                if (tmp != a->volume)
                    event->setPropertyByIndex(i, (void *)&a->volume, 1);
                break;
            }
            case 0x12: {
                int flags;
                event->getPropertyByIndex(0x10, &flags, 1);
                float v = a->maxDistance;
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
                if (a->minDistance >= zero)
                    event->setPropertyByIndex(i, (void *)&a->minDistance, 1);
                break;
            }
            case 3:
                event->setPropertyByIndex(i, (void *)&a->pitch, 1);
                basePitch = a->pitch;
                break;
            case 0x24: {
                int v = 0;
                event->getPropertyByIndex(i, &v, 1);
                if (v != a->fadeInMs)
                {
                    event->stop(1);
                    event->setPropertyByIndex(i, (void *)&a->fadeInMs, 1);
                }
                break;
            }
            case 0x25: {
                int v = 0;
                event->getPropertyByIndex(i, &v, 1);
                if (v != a->fadeOutMs)
                {
                    event->stop(1);
                    event->setPropertyByIndex(i, (void *)&a->fadeOutMs, 1);
                }
                break;
            }
            case 0x14:
                event->setPropertyByIndex(i, (void *)&a->coneInsideAngle, 1);
                break;
            case 0x15:
                event->setPropertyByIndex(i, (void *)&a->coneOutsideAngle, 1);
                break;
            case 0x16:
                event->setPropertyByIndex(i, (void *)&a->coneOutsideVolume, 1);
                break;
            case 0xb:
                event->setPropertyByIndex(i, (void *)&a->priority, 1);
                break;
            case 0x19:
                event->setPropertyByIndex(i, (void *)&a->dopplerScale, 1);
                break;
            case 0x13: {
                int mode = 0x80000;
                if (a->headRelative == 1)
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
FMOD::Event *EclipsePrivate::CContent_FMOD::GetEvent()
{
    return event;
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

// FUNCTION: 0x005BF2C0
bool GetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int *positionMs)
{
    if (group == 0)
        return false;
    int numChannels;
    int numGroups;
    FMOD::Channel *channel;
    FMOD::ChannelGroup *sub;
    if (group->getNumChannels(&numChannels) != FMOD_OK)
        return false;
    for (int i = 0; i < numChannels; ++i)
    {
        if (group->getChannel(i, &channel) == FMOD_OK && channel != 0)
        {
            if (channel->getPosition(positionMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
                return true;
        }
    }
    if (group->getNumGroups(&numGroups) == FMOD_OK)
    {
        for (int j = 0; j < numGroups; ++j)
        {
            if (group->getGroup(j, &sub) == FMOD_OK && sub != 0)
            {
                if (GetChannelGroupPositionMs(sub, positionMs))
                    return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x005BF380
bool GetChannelGroupSoundLengthMs(FMOD::ChannelGroup *channelGroup, unsigned int *outLengthMs)
{
    if (channelGroup == 0)
        return false;
    FMOD::ChannelGroup *group;
    int numGroups;
    FMOD::Sound *sound;
    int numChannels;
    if (channelGroup->getNumChannels(&numChannels) != FMOD_OK)
        return false;
    for (int i = 0; i < numChannels; ++i)
    {
        FMOD::Channel *channel;
        if (channelGroup->getChannel(i, &channel) == FMOD_OK && channel != 0 &&
            channel->getPosition(outLengthMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
        {

            if (channel->getCurrentSound(&sound) == FMOD_OK &&
                sound->getLength(outLengthMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
                return true;
        }
    }
    if (channelGroup->getNumGroups(&numGroups) == FMOD_OK)
    {
        for (int j = 0; j < numGroups; ++j)
        {

            if (channelGroup->getGroup(j, &group) == FMOD_OK && group != 0 &&
                GetChannelGroupSoundLengthMs(group, outLengthMs))
                return true;
        }
    }
    return false;
}

// FUNCTION: 0x005BF470
bool SetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int positionMs)
{
    if (group == 0)
        return false;
    int numChannels;
    int numGroups;
    FMOD::Channel *channel;
    FMOD::ChannelGroup *sub;
    if (group->getNumChannels(&numChannels) != FMOD_OK)
        return false;
    for (int i = 0; i < numChannels; ++i)
    {
        if (group->getChannel(i, &channel) == FMOD_OK && channel != 0)
        {
            if (channel->setPosition(positionMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
                return true;
        }
    }
    if (group->getNumGroups(&numGroups) == FMOD_OK)
    {
        for (int j = 0; j < numGroups; ++j)
        {
            if (group->getGroup(j, &sub) == FMOD_OK && sub != 0)
            {
                if (SetChannelGroupPositionMs(sub, positionMs))
                    return true;
            }
        }
    }
    return false;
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
bool EclipsePrivate::CContent_FMOD::GetGroupName(ECBase::ECString *outName)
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
                *outName = name;
                return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005BF950_EclipsePrivate_CContentBank_FMOD_Unload.cpp
// FUNCTION: 0x005BF950
void EclipsePrivate::CContentBank_FMOD::Unload()
{
    if (handle)
    {
        handle->release();
        handle = 0;
    }
}

// From
// src/Audio/0x005BF970_EclipsePrivate_CContentBank_FMOD_GetMemoryUsedKB.cpp
// FUNCTION: 0x005BF970
unsigned int EclipsePrivate::CContentBank_FMOD::GetMemoryUsedKB()
{
    if (handle)
    {
        unsigned int bytes = 0;
        if (handle->getMemoryInfo(FMOD_MEMBITS_ALL, FMOD_EVENT_MEMBITS_ALL, &bytes, 0) == FMOD_OK)
        {
            return bytes >> 10;
        }
    }
    return 0xffffffff;
}

namespace EclipsePrivate
{
// FUNCTION: 0x005BF9B0
ReverbChannelGroup::ReverbChannelGroup() : fadeRemaining(0.0f)
{
    FMOD_REVERB_PROPERTIES off = FMOD_PRESET_OFF;
    dsp = 0;
    group = 0;
    propsA0 = off;
    fadeSeconds = 0.33f;
    props24 = off;
    props11C = off;
}

// FUNCTION: 0x005BFAE0
ReverbChannelGroup::~ReverbChannelGroup()
{
    if (dsp != 0)
    {
        dsp->setBypass(true);
    }
}

// FUNCTION: 0x005BFB40
bool ReverbChannelGroup::CreateGroupAndDSP(const char *name, int id, ReverbChannelGroup *parent, bool createDSP)
{
    reverbInstance = id;
    if (parent == 0)
    {
        if (!createDSP)
        {
            FMOD::ChannelGroup *master;
            int r = g_fmodSystem->getMasterChannelGroup(&master);
            if (r == 0)
            {
                group = master;
                return true;
            }
            return false;
        }
    }
    int r = g_fmodSystem->createChannelGroup(name, &group);
    if (r != 0)
        return false;
    if (createDSP)
    {
        // createChannelGroup succeeded, so r is zero.
        FMOD::DSP **pdsp = &dsp + r;
        r = g_fmodSystem->createDSPByType(FMOD_DSP_TYPE_SFXREVERB, pdsp);
        if (r != 0)
            return false;
        group->addDSP(dsp, (FMOD::DSPConnection **)r);
        dsp->setBypass(true);
    }
    if (parent != 0)
    {
        FMOD::ChannelGroup *p = parent->group;
        if (p != 0)
        {
            p->addGroup(group);
        }
        else
        {
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x005BFC00
void ReverbChannelGroup::BlendInt(int target, int start, int *out)
{
    float s = (float)start;
    s = s + ((float)target - s) * (1.0f - fadeRemaining);
    *out = (int)s;
}

// FUNCTION: 0x005BFC40
void ReverbChannelGroup::BlendFloat(float target, float start, float *out)
{
    *out = (1.0f - fadeRemaining) * (target - start) + start;
}

// FUNCTION: 0x005BFC70
bool ReverbChannelGroup::ApplyToDSP(FMOD_REVERB_PROPERTIES *props, float dryLevel)
{
    int count;
    if (dsp == 0)
        return false;
    if (dsp->getNumParameters(&count) != FMOD_OK)
        return false;
    for (int i = 0; i < count; ++i)
    {
        switch (i)
        {
        case FMOD_DSP_SFXREVERB_DRYLEVEL:
            dsp->setParameter(i, dryLevel);
            break;
        case FMOD_DSP_SFXREVERB_ROOM:
            dsp->setParameter(i, (float)props->Room);
            break;
        case FMOD_DSP_SFXREVERB_ROOMHF:
            dsp->setParameter(i, (float)props->RoomHF);
            break;
        case FMOD_DSP_SFXREVERB_ROOMROLLOFFFACTOR:
            dsp->setParameter(i, props->RoomRolloffFactor);
            break;
        case FMOD_DSP_SFXREVERB_DECAYTIME:
            dsp->setParameter(i, props->DecayTime);
            break;
        case FMOD_DSP_SFXREVERB_DECAYHFRATIO:
            dsp->setParameter(i, props->DecayHFRatio);
            break;
        case FMOD_DSP_SFXREVERB_REFLECTIONSLEVEL:
            dsp->setParameter(i, (float)props->Reflections);
            break;
        case FMOD_DSP_SFXREVERB_REFLECTIONSDELAY:
            dsp->setParameter(i, props->ReflectionsDelay);
            break;
        case FMOD_DSP_SFXREVERB_REVERBLEVEL:
            dsp->setParameter(i, (float)props->Reverb);
            break;
        case FMOD_DSP_SFXREVERB_REVERBDELAY:
            dsp->setParameter(i, props->ReverbDelay);
            break;
        case FMOD_DSP_SFXREVERB_DIFFUSION:
            dsp->setParameter(i, props->Diffusion);
            break;
        case FMOD_DSP_SFXREVERB_DENSITY:
            dsp->setParameter(i, props->Density);
            break;
        case FMOD_DSP_SFXREVERB_HFREFERENCE:
            dsp->setParameter(i, props->HFReference);
            break;
        case FMOD_DSP_SFXREVERB_ROOMLF:
            dsp->setParameter(i, (float)props->RoomLF);
            break;
        case FMOD_DSP_SFXREVERB_LFREFERENCE:
            dsp->setParameter(i, props->LFReference);
            break;
        default:
            break;
        }
    }
    return true;
}

} // namespace EclipsePrivate

// From src/Audio/0x005BFDF0_EclipsePrivate_CMusicThemeContent_FMOD_SetTrack.cpp
// FUNCTION: 0x005BFDF0
bool EclipsePrivate::CMusicThemeContent_FMOD::SetTrack(ECBase::ECString *name, bool p2, bool p3)
{
    if (pendingTrack == L"" && currentTrack == *name && playState == 8)
        return true;
    if (p3 || *name == L"death")
        returnToMainOnEnd = 0;
    pendingTrack = *name;
    pendingReturnToMainOnEnd = p2;
    return true;
}

// From src/Audio/0x005BFE60_IsMusicEventPlaying.cpp
// FUNCTION: 0x005BFE60
bool EclipsePrivate::CMusicThemeContent_FMOD::IsMusicEventPlaying(FMOD::Event *event, bool needChannels)
{
    if (event == 0)
        return false;
    int res = event->getState((unsigned *)&event);
    if (res != 0)
        return false;
    unsigned char flags = *(unsigned char *)&event;
    bool result = false;
    if (needChannels != (res != 0))
    {
        if (!(flags & 8))
            return false;
        if (flags & 0x10)
            result = true;
    }
    else
    {
        if (flags & 0x18)
            result = true;
    }
    if (!result)
        return false;
    return true;
}

// From src/Audio/0x005BFEA0_StopMusicEvent.cpp
// FUNCTION: 0x005BFEA0
void EclipsePrivate::CMusicThemeContent_FMOD::StopMusicEvent(FMOD::Event *event, bool immediate)
{
    if (event != 0)
    {
        event->setPaused(false);
        event->stop(immediate);
    }
}

// From
// src/Audio/0x005BFEC0_EclipsePrivate_CMusicThemeContent_FMOD_StopAllEvents.cpp
// FUNCTION: 0x005BFEC0
void EclipsePrivate::CMusicThemeContent_FMOD::StopAllEvents(bool param_1)
{
    StopMusicEvent(currentEvent, param_1);
    StopMusicEvent(mainEvent, param_1);
    StopMusicEvent(combatEvent, param_1);
    StopMusicEvent(stingerEvent, param_1);
    StopMusicEvent(deathEvent, param_1);
    StopMusicEvent(fromMainStinger, param_1);
    StopMusicEvent(toMainStinger, param_1);
}

// From
// src/Audio/0x005BFF20_EclipsePrivate_CMusicThemeContent_FMOD_SetPaused.cpp
// FUNCTION: 0x005BFF20
void EclipsePrivate::CMusicThemeContent_FMOD::SetPaused(bool paused)
{
    if (mainEvent != 0)
        ((FMOD::Event *)(mainEvent))->setPaused(paused);
    if (combatEvent != 0)
        ((FMOD::Event *)(combatEvent))->setPaused(paused);
    if (deathEvent != 0)
        ((FMOD::Event *)(deathEvent))->setPaused(paused);
    if (stingerEvent != 0)
        ((FMOD::Event *)(stingerEvent))->setPaused(paused);
}

// From src/Audio/0x005BFF70_SetMusicEventVolume.cpp
// FUNCTION: 0x005BFF70
void EclipsePrivate::CMusicThemeContent_FMOD::SetMusicEventVolume(FMOD::Event *event, float volume)
{
    if (event != 0)
    {
        float cur = 1.0f;
        if (event->getVolume(&cur) == 0 && cur != volume)
        {
            event->setVolume(volume);
        }
    }
}

// From
// src/Audio/0x005BFFC0_EclipsePrivate_CMusicThemeContent_FMOD_SetVolume.cpp
// FUNCTION: 0x005BFFC0
void EclipsePrivate::CMusicThemeContent_FMOD::SetVolume(float volume)
{
    musicVolume = volume;
    float s;
    double v = volume * duckVolume;
    volume = (float)v;
    s = (float)(v * fadeInProgress);
    SetMusicEventVolume(currentEvent, s);
    SetMusicEventVolume(previousEvent, volume);
    SetMusicEventVolume(deathEvent, volume);
    SetMusicEventVolume(stingerEvent, volume);
    SetMusicEventVolume(fromMainStinger, volume);
    SetMusicEventVolume(toMainStinger, volume);
}

// From src/Audio/0x005C0060_SetMusicEventPitch.cpp
// FUNCTION: 0x005C0060
void EclipsePrivate::CMusicThemeContent_FMOD::SetMusicEventPitch(FMOD::Event *event, float pitch)
{
    if (event != 0)
    {
        float cur = 1.0f;
        if (event->getPitch(&cur, FMOD_EVENT_PITCHUNITS_RAW) == 0 && cur != pitch)
        {
            event->setPitch(pitch, FMOD_EVENT_PITCHUNITS_RAW);
        }
    }
}

// From src/Audio/0x005C00B0_EclipsePrivate_CMusicThemeContent_FMOD_SetPitch.cpp
// FUNCTION: 0x005C00B0
void EclipsePrivate::CMusicThemeContent_FMOD::SetPitch(float pitch)
{
    musicPitch = pitch;
    float p = pitch + duckPitch;
    SetMusicEventPitch(mainEvent, p);
    SetMusicEventPitch(combatEvent, p);
    SetMusicEventPitch(deathEvent, p);
}

// From src/Audio/0x005C0110_SetMusicStateParameter.cpp
// FUNCTION: 0x005C0110
void EclipsePrivate::CMusicThemeContent_FMOD::SetMusicStateParameter(FMOD::Event *ev, float value)
{
    if (ev)
    {
        FMOD::EventParameter *p;
        if (((FMOD::Event *)ev)->getParameter("music_state", &p) == 0)
        {
            p->setValue(value);
        }
    }
}

// From
// src/Audio/0x005C0150_EclipsePrivate_CMusicThemeContent_FMOD_SetMusicState.cpp
// FUNCTION: 0x005C0150
bool EclipsePrivate::CMusicThemeContent_FMOD::SetMusicState(float value)
{
    int state = playState;
    musicStateValue = value;
    if (state != 9 && state != 2)
    {
        SetMusicStateParameter(mainEvent, value);
        SetMusicStateParameter(combatEvent, value);
        SetMusicStateParameter(deathEvent, value);
    }
    return true;
}

// From
// src/Audio/0x005C01B0_EclipsePrivate_CMusicThemeContent_FMOD_IsPlaying.cpp
// FUNCTION: 0x005C01B0
bool EclipsePrivate::CMusicThemeContent_FMOD::IsPlaying(bool needChannels)
{
    if (playState == 1)
    {
        return false;
    }
    if (IsMusicEventPlaying(currentEvent, needChannels))
    {
        return true;
    }
    return IsMusicEventPlaying(previousEvent, needChannels) ? true : false;
}

// From
// src/Audio/0x005C0200_EclipsePrivate_CMusicThemeContent_FMOD_HasTrackEnded.cpp
// FUNCTION: 0x005C0200
bool EclipsePrivate::CMusicThemeContent_FMOD::HasTrackEnded()
{
    if (playState != 8)
        return false;
    if (currentEvent != 0)
    {
        unsigned int state;
        if (currentEvent->getState(&state) == 0 && (state & 0x10) != 0)
            return false;
    }
    if (previousEvent != 0)
    {
        unsigned int state;
        if (previousEvent->getState(&state) == 0 && (state & 0x10) != 0)
            return false;
    }
    return true;
}

// FUNCTION: 0x005C0260
EclipsePrivate::CContent *EclipsePrivate::CContentRenderer_FMOD::CreateContent()
{
    return new CContent_FMOD();
}

// From src/Audio/0x005C02D0_FMODFileCloseCallback.cpp
// Candidate for 0x005C02D0 FMODFileCloseCallback.

// FUNCTION: 0x005C02D0
FMOD_RESULT F_CALLBACK FMODFileCloseCallback(void *handle, void *userData)
{
    FMODFileHandle *h = static_cast<FMODFileHandle *>(handle);
    if (h == 0)
    {
        return (FMOD_RESULT)((int)h + FMOD_ERR_INVALID_PARAM);
    }
    if (h->file != 0)
    {
        delete h->file;
    }
    else
    {
        h->resource.Release();
    }
    h->~FMODFileHandle();
    ::operator delete(h);
    return FMOD_OK;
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

// From
// src/Audio/0x005C0940_EclipsePrivate_CContentBank_FMOD_CContentBank_FMOD.cpp
// FUNCTION: 0x005C0940
EclipsePrivate::CContentBank_FMOD::~CContentBank_FMOD()
{
    Unload();
}

namespace EclipsePrivate
{
// From src/Audio/0x005C09A0_ReverbChannelGroup_UpdateFade.cpp
// FUNCTION: 0x005C09A0
void ReverbChannelGroup::ReverbChannelGroup_UpdateFade(float dt)
{
    float zero = 0.0f;
    if (fadeRemaining > zero)
    {
        fadeRemaining = fadeRemaining - dt / fadeSeconds;
        BlendInt(props24.Room, propsA0.Room, &props11C.Room);
        if (dsp != 0)
        {
            if (props11C.Room > -10000)
                dsp->setBypass(false);
            else
                dsp->setBypass(true);
        }
        if (fadeRemaining > zero)
        {
            BlendFloat(props24.AirAbsorptionHF, propsA0.AirAbsorptionHF, &props11C.AirAbsorptionHF);
            BlendFloat(props24.DecayHFRatio, propsA0.DecayHFRatio, &props11C.DecayHFRatio);
            BlendFloat(props24.DecayLFRatio, propsA0.DecayLFRatio, &props11C.DecayLFRatio);
            BlendFloat(props24.DecayTime, propsA0.DecayTime, &props11C.DecayTime);
            BlendFloat(props24.Density, propsA0.Density, &props11C.Density);
            BlendFloat(props24.Diffusion, propsA0.Diffusion, &props11C.Diffusion);
            BlendFloat(props24.EchoDepth, propsA0.EchoDepth, &props11C.EchoDepth);
            BlendFloat(props24.EchoTime, propsA0.EchoTime, &props11C.EchoTime);
            BlendFloat(props24.EnvDiffusion, propsA0.EnvDiffusion, &props11C.EnvDiffusion);
            BlendInt(props24.Environment, propsA0.Environment, &props11C.Environment);
            BlendFloat(props24.EnvSize, propsA0.EnvSize, &props11C.EnvSize);
            BlendFloat(props24.HFReference, propsA0.HFReference, &props11C.HFReference);
            BlendFloat(props24.LFReference, propsA0.LFReference, &props11C.LFReference);
            BlendFloat(props24.ModulationDepth, propsA0.ModulationDepth, &props11C.ModulationDepth);
            BlendFloat(props24.ModulationTime, propsA0.ModulationTime, &props11C.ModulationTime);
            BlendInt(props24.Reflections, propsA0.Reflections, &props11C.Reflections);
            BlendFloat(props24.ReflectionsDelay, propsA0.ReflectionsDelay, &props11C.ReflectionsDelay);
            BlendInt(props24.Reverb, propsA0.Reverb, &props11C.Reverb);
            BlendFloat(props24.ReverbDelay, propsA0.ReverbDelay, &props11C.ReverbDelay);
            BlendInt(props24.RoomHF, propsA0.RoomHF, &props11C.RoomHF);
            BlendInt(props24.RoomLF, propsA0.RoomLF, &props11C.RoomLF);
            BlendFloat(props24.RoomRolloffFactor, propsA0.RoomRolloffFactor, &props11C.RoomRolloffFactor);
        }
        else
        {
            FMOD::DSP *old = dsp;
            fadeRemaining = 0.0f;
            props11C = props24;
            if (old != 0)
            {
                if (props24.Room <= -10000)
                    old->setBypass(true);
                else
                    old->setBypass(false);
            }
        }
        if (dsp != 0)
        {
            ApplyToDSP(&props11C, 0.0f);
            return;
        }
        FMOD::EventSystem *fs = g_fmodEventSystem;
        if (fs != 0)
        {
            props11C.Instance = reverbInstance - 1;
            fs->setReverbProperties(&props11C);
        }
    }
}

} // namespace EclipsePrivate

// From
// src/Audio/0x005C0D50_EclipsePrivate_CMusicThemeContent_FMOD_HasProjectFileChanged.cpp
// FUNCTION: 0x005C0D50
bool EclipsePrivate::CMusicThemeContent_FMOD::HasProjectFileChanged()
{
    if (fevProjectName.empty())
        return false;
    ECBase::ECString tmp = fevProjectName + L".fev";
    ECBase::ECString name(tmp);
    ECResMan::Manager()->ResolveFilePath(&name);
    return name != &projectPath;
}

// From src/Audio/0x005C0E20_EclipsePrivate_CMusicThemeContent_FMOD_SetTheme.cpp
// FUNCTION: 0x005C0E20
bool EclipsePrivate::CMusicThemeContent_FMOD::SetTheme(const ECBase::ECString &name, int delay)
{
    ECBase::ECString copy(name);
    Normalize(copy, L"\\", L"/");
    if (pendingTheme == copy)
        return true;
    if (currentTheme == copy && playState != 1)
        return true;
    int idx = copy.Find(L"/", 0);
    if (idx < 0)
        return false;
    fevProjectName = copy.Left(idx);
    themeGroupName = copy.CheckedSubstring(idx + 1, 0xffffffff);
    pendingTrack.Assign(L"");
    pendingTheme = copy;
    if (delay > 0)
    {
        themeDelay = delay;
        playState = 9;
    }
    else
    {
        StopAllEvents(0);
        playState = 2;
        themeDelay = 0;
    }
    return true;
}

// From src/Audio/0x005C1010_EclipsePrivate_CMusicThemeContent_FMOD_Stop.cpp
// FUNCTION: 0x005C1010
void EclipsePrivate::CMusicThemeContent_FMOD::Stop(int unused)
{
    StopAllEvents(0);
    playState = 1;
    pendingTrack.Assign(L"");
    themeDelay = 0;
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

// From src/Audio/0x005C1240_EclipsePrivate_CContentBank_FMOD_Precache.cpp
// FUNCTION: 0x005C1240
bool EclipsePrivate::CContentBank_FMOD::Precache(bool param_1)
{
    if (handle == 0)
    {
        return false;
    }
    int count;
    if (handle->getNumGroups(&count) != FMOD_OK)
    {
        return false;
    }
    int i = 0;
    while (i < count)
    {
        FMOD::EventGroup *group;
        if (handle->getGroupByIndex(i, false, &group) == FMOD_OK)
        {
            if ((param_1
                     ? group->loadEventData(FMOD_EVENT_RESOURCE_SAMPLES, FMOD_EVENT_DEFAULT)
                     : group->loadEventData(FMOD_EVENT_RESOURCE_STREAMS_AND_SAMPLES, FMOD_EVENT_DEFAULT)) == FMOD_OK)
            {
                ++i;
                continue;
            }
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L" Failed to precache fmod project %s", name.c_str());
            return false;
        }
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L" Failed to precache fmod project %s", name.c_str());
            return false;
        }
    }
    return true;
}

// VC8 reproduces the string temporary offsets with GetDebugText before the
// strict /GS methods. From
// src/Audio/0x005C13A0_EclipsePrivate_CMusicThemeContent_FMOD_GetDebugText.cpp
// FUNCTION: 0x005C13A0
void EclipsePrivate::CMusicThemeContent_FMOD::GetDebugText(ECBase::ECString *out)
{
    ECBase::ECString s;
    ECBase::ECString::Format(&s, L"Music theme= '%s', track= '%s' ", currentTheme.c_str(), currentTrack.c_str());
    out->append(s);
    if (!pendingTrack.empty())
    {
        ECBase::ECString::Format(&s, L"sw to track= '%s'", pendingTrack.c_str());
        out->append(s);
    }
    if (!pendingTheme.empty())
    {
        ECBase::ECString::Format(&s, L"sw to theme= '%s'", pendingTheme.c_str());
        out->append(s);
    }
    float musicState = -2.0f;
    out->append(L"(int = ");
    out->append(ECBase::ECString((long)playState, 0));
    out->append(L")");
    if (currentEvent != 0)
    {
        FMOD::EventParameter *p1;
        if (currentEvent->getParameter("music_state", &p1) == 0)
            ((FMOD::EventParameter *)p1)->getValue(&musicState);
        if (IsMusicEventPlaying(currentEvent, false))
        {
            float vol = -1.0f;
            FMOD::EventParameter *p2;
            if (currentEvent->getParameter("volume", &p2) == 0)
                ((FMOD::EventParameter *)p2)->getValue(&vol);
            ECBase::ECString::Format(&s, L" main fdin=%2.2f ", (double)vol);
            out->append(s);
            bool paused = true;
            currentEvent->getPaused(&paused);
            if (paused)
                out->append(L" (paused) ");
        }
    }
    if (previousEvent != 0 && IsMusicEventPlaying(previousEvent, false))
    {
        float vol = -1.0f;
        FMOD::EventParameter *p3;
        if (previousEvent->getParameter("volume", &p3) == 0)
            ((FMOD::EventParameter *)p3)->getValue(&vol);
        ECBase::ECString::Format(&s, L" combat fdin=%2.2f ", (double)vol);
        out->append(s);
        bool paused = true;
        previousEvent->getPaused(&paused);
        if (paused)
            out->append(L" (paused) ");
    }
    if (stingerEvent != 0 && IsMusicEventPlaying(stingerEvent, false))
        out->append(L" playin sting main ");
    bool b3 = IsMusicEventPlaying(currentEvent, false);
    bool b4 = IsMusicEventPlaying(currentEvent, true);
    unsigned int pos = 1;
    bool starving = false;
    if (currentEvent != 0)
    {
        FMOD::ChannelGroup *grp;
        if (currentEvent->getChannelGroup(&grp) == 0)
            GetChannelGroupPositionMs(grp, &pos);
        unsigned int st;
        if (currentEvent->getState(&st) == 0 && (st & 0x40))
            starving = true;
    }
    if (starving)
        ECBase::ECString::Format(&s,
                                 L" : STARVING! : music state= %2.1f, pPlaying = "
                                 L"%d active = %d  pos = %d",
                                 (double)musicState, b3, b4, pos);
    else
        ECBase::ECString::Format(&s, L" : music state= %2.1f, pPlaying = %d active = %d  pos = %d", (double)musicState,
                                 b3, b4, pos);
    out->append(s);
}

// FUNCTION: 0x005C1770 ECBase::ECDynArray<unsigned int>::At

// FUNCTION: 0x005C17A0
bool EclipsePrivate::CContentRenderer_FMOD::GetReverbDebugText(ECBase::ECString *out)
{
    for (unsigned i = 1; i < g_reverbChannelGroups.InlineSize(); ++i)
    {
        ECBase::ECString sys;
        ReverbChannelGroup **p =
            i < g_reverbChannelGroups.InlineSize() ? &g_reverbChannelGroups.RawFirst()[i] : &g_nullReverbChannelGroup;
        ECBase::ECString::Format((void *)&sys, L"<%s>SYS, ", (*p)->GetName().c_str());
        out->append(sys);
    }
    return true;
}

// FUNCTION: 0x005C18C0
bool __cdecl FindReverbChannelGroupIndex(const ECBase::ECString &name, unsigned int *index)
{
    using namespace EclipsePrivate;
    unsigned int count = g_reverbChannelGroups.InlineSize();
    unsigned int i = 0;
    while (i < count)
    {
        if (ReverbGroupAt(i)->GetName().operator==(name))
        {
            *index = i;
            return true;
        }
        ++i;
    }
    return false;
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
                slot->ReverbChannelGroup_UpdateFade(dt);
            }
        }
        FMOD::EventSystem *ev = g_fmodEventSystem;
        if (ev != 0)
        {
            ev->update();
        }
    }
}

// FUNCTION: 0x005C1A40
void *__cdecl GetReverbChannelGroup(unsigned int index)
{
    using namespace EclipsePrivate;
    if (index < g_reverbChannelGroups.InlineSize())
    {
        ReverbChannelGroup **entry = &g_reverbChannelGroups.CheckedAt(index);
        _ReadWriteBarrier();
        return *entry;
    }
    return 0;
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
FMOD::EventParameter *EclipsePrivate::CContent_FMOD::GetParameter(void *param)
{
    if (event != 0)
    {
        FMOD::EventParameter *out = 0;
        ECBase::PoolCharString name = static_cast<ECBase::ECString *>(param)->ToNarrow();
        if (event->getParameter(name.c_str(), (FMOD::EventParameter **)&out) == 0)
        {
            return out;
        }
    }
    return 0;
}

// From src/Audio/0x005C2050_EclipsePrivate_CContentBank_FMOD_Load.cpp
// FUNCTION: 0x005C2050
bool EclipsePrivate::CContentBank_FMOD::Load()
{
    FMOD::EventSystem *fm = g_fmodEventSystem;
    if (fm == 0)
    {
        _ReadWriteBarrier();
        return false;
    }
    int hr;
    {
        ECBase::ECString path;
        path = name + L".fev";
        hr = fm->load(path.ToNarrow().c_str(), 0, &handle);
    }
    if (hr != 0)
    {
        _ReadWriteBarrier();
        return false;
    }
    return true;
}

// From src/Audio/0x005C2160_EclipsePrivate_CContentBank_FMOD_PrecacheGroup.cpp
// FUNCTION: 0x005C2160
bool EclipsePrivate::CContentBank_FMOD::PrecacheGroup(ECBase::ECString *param_1, bool param_2)
{
    if (handle == 0)
    {
        return false;
    }
    ECBase::PoolCharString buf = param_1->ToNarrow();
    FMOD::EventGroup *group;
    FMOD_RESULT r = handle->getGroup(buf.c_str(), false, &group);
    if (r == FMOD_OK)
    {
        FMOD_RESULT rr;
        if (param_2)
            rr = group->loadEventData(FMOD_EVENT_RESOURCE_SAMPLES, FMOD_EVENT_DEFAULT);
        else
            rr = group->loadEventData(FMOD_EVENT_RESOURCE_STREAMS_AND_SAMPLES, FMOD_EVENT_DEFAULT);
        if (rr == FMOD_OK)
        {
            return true;
        }
        ECBase::ECString tmp;
        ECBase::ECString::Format(&tmp, L" Failed to precache event group from fmod project %s", name.c_str());
    }
    return false;
}

// From
// src/Audio/0x005C2290_EclipsePrivate_CContentBank_FMOD_GetGroupProperty.cpp
// FUNCTION: 0x005C2290
bool EclipsePrivate::CContentBank_FMOD::GetGroupProperty(ECBase::ECString *groupName, ECBase::ECString *propertyName,
                                                         int *outValue)
{
    if (handle)
    {
        ECBase::PoolCharString narrowGroup = groupName->ToNarrow();
        FMOD::EventGroup *group;
        FMOD_RESULT result = handle->getGroup(narrowGroup.c_str(), false, &group);
        if (result == FMOD_OK)
        {
            ECBase::PoolCharString narrowProperty = propertyName->ToNarrow();
            int value;
            result = group->getProperty(narrowProperty.c_str(), &value);
            if (result == FMOD_OK)
            {
                *outValue = value;
                return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005C23E0_ReverbChannelGroup_SetPreset.cpp
// FUNCTION: 0x005C23E0
bool EclipsePrivate::ReverbChannelGroup::ReverbChannelGroup_SetPreset(const ECBase::ECString &presetName,
                                                                      float fadeGate, float unused)
{
    ECBase::ECString *nameWString = const_cast<ECBase::ECString *>(&presetName);
    FMOD::EventSystem *fmod = g_fmodEventSystem;
    if (!fmod)
        return false;
    FMOD_REVERB_PROPERTIES p = FMOD_PRESET_OFF;
    if (!nameWString->empty())
    {
        if (*nameWString == L"force_generic")
        {
            FMOD_REVERB_PROPERTIES g = FMOD_PRESET_GENERIC;
            p = g;
        }
        else
        {
            ECBase::PoolCharString tmp = nameWString->ToNarrow();
            fmod->getReverbPreset(tmp.c_str(), &p, 0);
        }
    }
    // Release builds strip a debug log branch here, leaving dead unwind state 1 (prev=-1, action=0) in 0x00BAF240
    // and allowing VC8 to eliminate the dead _Tidy reset stores on tmp above.
    if (0)
    {
        ECBase::PoolCharString dead;
        fmod->getReverbPreset(dead.c_str(), &p, 0);
    }
    name = *nameWString;
    int m = reverbInstance;
    if (m > 0)
    {
        if (m > 3)
            return false;
        fadeRemaining = 1.0f;
        p.Instance = m - 1;
        props24 = p;
        int result;
        if (fadeGate == 0.0f)
        {
            propsA0 = p;
            props11C = p;
            result = fmod->setReverbProperties(&p);
        }
        else
        {
            propsA0 = props11C;
            result = 0;
        }
        return result == 0;
    }
    return false;
}

// FUNCTION: 0x005C27A0
bool EclipsePrivate::CMusicThemeContent_FMOD::LoadTheme()
{
    FMOD::EventSystem *__restrict system = g_fmodEventSystem;
    ECBase::PoolCharString projectName = fevProjectName.ToNarrow();
    const char *projectNameStr = projectName.c_str();
    ECBase::ECString fileName = fevProjectName + L".fev";
    ECBase::PoolCharString fileNameA = fileName.ToNarrow();
    const char *fileNameStr = fileNameA.c_str();
    ECBase::ECString path(fileName);
    ECResMan::Manager()->ResolveFilePath(&path);

    FMOD::EventProject *project = 0;
    FMOD_RESULT res = system->getProject(projectNameStr, &project);
    if ((res == FMOD_OK && project != eventProject) || (path != &projectPath))
    {
        if (res == FMOD_OK && project != 0)
        {
            project->release();
            project = 0;
        }
        eventProject = 0;
        projectPath = g_emptyString;
    }

    if (eventProject == 0)
    {
        project = 0;
        res = system->getProject(projectNameStr, &project);
        if (res != FMOD_OK)
        {
            res = system->load(fileNameStr, 0, &project);
            if (res != FMOD_OK)
            {
                pendingTheme.Assign(L"");
                return false;
            }
            FMOD::EventGroup *precache;
            res = project->getGroup("_stingerprecache", false, &precache);
            if (res == FMOD_OK)
            {
                precache->loadEventData(FMOD_EVENT_RESOURCE_SAMPLES, FMOD_EVENT_DEFAULT);
            }
            eventProject = project;
            projectPath = path;
        }
        else
        {
            pendingTheme.Assign(L"");
            return false;
        }
    }
    ECBase::PoolCharString groupName = themeGroupName.ToNarrow();
    const char *groupNameStr = groupName.c_str();
    currentTrack.Assign(L"");
    res = eventProject->getGroup(groupNameStr, false, &themeGroup);
    if (res != FMOD_OK)
    {
        themeGroup = 0;
        pendingTheme.Assign(L"");
        return false;
    }

    currentTheme = pendingTheme;
    pendingTheme.Assign(L"");
    playState = 1;

    if (mainEvent == 0)
    {
        if (themeGroup->getEvent("main", FMOD_EVENT_NONBLOCKING, &mainEvent) == FMOD_OK)
        {
            float val = -60.0f;
            mainEvent->setPropertyByIndex(0x22, &val, true);
            mainEvent->getPropertyByIndex(3, &musicPitch, false);
            mainEvent->getPropertyByIndex(0x24, &mainFadeInMs, true);
            int zero = 0;
            mainEvent->setPropertyByIndex(0x24, &zero, true);
        }
    }

    if (combatEvent == 0)
    {
        if (themeGroup->getEvent("combat", FMOD_EVENT_NONBLOCKING, &combatEvent) == FMOD_OK)
        {
            float val = -60.0f;
            combatEvent->setPropertyByIndex(0x22, &val, true);
            combatEvent->getPropertyByIndex(0x24, &combatFadeInMs, true);
            int zero = 0;
            combatEvent->setPropertyByIndex(0x24, &zero, true);
        }
    }

    res = themeGroup->getGroup("stingers", true, &stingerGroup);
    if (res == FMOD_OK)
    {
        if (stingerGroup->getEvent("from_main", FMOD_EVENT_NONBLOCKING, &fromMainStinger) == FMOD_OK)
        {
            fromMainStinger->setPaused(true);
            if (fromMainStinger->start() != FMOD_OK)
            {
                fromMainStinger = 0;
            }
        }
        res = stingerGroup->getEvent("to_main", FMOD_EVENT_NONBLOCKING, &toMainStinger);
        if (res == FMOD_OK)
        {
            toMainStinger->setPaused(true);
            res = toMainStinger->start();
            if (res != FMOD_OK)
            {
                toMainStinger = 0;
            }
        }
    }

    SetMusicState(musicStateValue);
    switchPositionMs = 0;
    returnToMainOnEnd = false;
    return true;
}

// FUNCTION: 0x005C2D00
bool EclipsePrivate::CMusicThemeContent_FMOD::SwitchTrack(ECBase::ECString *name)
{
    bool flag = false;
    if (!(currentTrack != name))
        return false;

    returnToMainOnEnd = false;
    if (*name == L"death")
    {
        if (deathEvent == 0)
        {
            if (themeGroup == 0)
                return false;
            if (themeGroup->getEvent("death", FMOD_EVENT_NONBLOCKING, &deathEvent) != FMOD_OK)
                return false;
            float val = -60.0f;
            deathEvent->setPropertyByIndex(0x22, &val, true);
            SetMusicStateParameter(deathEvent, musicStateValue);
        }
        flag = true;
        previousEvent = currentEvent;
        currentEvent = deathEvent;
    }
    else if (*name == L"combat")
    {
        if (combatEvent == 0)
            return false;
        flag = true;
        previousEvent = currentEvent;
        currentEvent = combatEvent;
        fadeInMs = combatFadeInMs;
    }
    else if (*name == L"main")
    {
        if (currentTrack == "combat")
            flag = true;
        previousEvent = currentEvent;
        currentEvent = mainEvent;
        fadeInMs = mainFadeInMs;
    }
    else
    {
        ECBase::PoolCharString narrow = name->ToNarrow();
        const char *narrowStr = narrow.c_str();
        FMOD::Event *ev;
        if (themeGroup != 0 && themeGroup->getEvent(narrowStr, FMOD_EVENT_NONBLOCKING, &ev) == FMOD_OK)
        {
            float val = -60.0f;
            ev->setPropertyByIndex(0x22, &val, true);
            SetMusicStateParameter(ev, musicStateValue);
            previousEvent = currentEvent;
            currentEvent = ev;
            fadeInMs = mainFadeInMs;
            returnToMainOnEnd = pendingReturnToMainOnEnd;
        }
        else
        {
            return false;
        }
    }

    previousTrack = currentTrack;
    currentTrack = *name;
    if (currentEvent == 0)
        return false;

    if (stingerGroup == 0)
    {
        if (previousEvent != 0 && IsMusicEventPlaying(previousEvent, false))
            themeGroup->getGroup("stingers", true, &stingerGroup);
    }

    if (stingerGroup != 0 && previousEvent != 0 && flag)
    {
        if (stingerEvent != 0)
            stingerEvent->stop(true);
        stingerEvent = 0;
        if (*name == L"combat")
        {
            stingerEvent = fromMainStinger;
        }
        else if (*name == L"main")
        {
            stingerEvent = toMainStinger;
        }
        else if (*name == L"death")
        {
            stingerGroup->getEvent("to_death", FMOD_EVENT_NONBLOCKING, &stingerEvent);
        }
        if (stingerEvent != 0)
        {
            float val = -60.0f;
            stingerEvent->setPropertyByIndex(0x22, &val, true);
            stingerEvent->setPaused(true);
            stingerEvent->start();
            SetEventReverbInstance(stingerEvent, -1);
        }
    }

    currentEvent->setPaused(true);
    fadeInProgress = 1.0f;
    playState = 3;
    return true;
}

// FUNCTION: 0x005C30A0
bool SetReverbChannelGroupPreset(int index, const ECBase::ECString &name, float unused, float time)
{
    using namespace EclipsePrivate;
    if (index < (int)g_reverbChannelGroups.InlineSize() && index > 0)
    {
        ReverbChannelGroup *group = ReverbGroupAt(index);
        if (group)
        {
            float fade = g_reverbDefaultFadeSeconds;
            if (time >= 0.0f)
                fade = time;
            return group->ReverbChannelGroup_SetPreset(name, fade, 0.0f);
        }
    }
    return false;
}

// FUNCTION: 0x005C3130
void EclipsePrivate::CContentRenderer_FMOD::GetCategoryDebugText(ECBase::ECString *output)
{
    ECBase::ECString *out = output;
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

// From src/Audio/0x005C32D0_EclipsePrivate_CContent_FMOD_IsAmbientVO.cpp
// FUNCTION: 0x005C32D0
bool EclipsePrivate::CContent_FMOD::IsAmbientVO(ECBase::ECString *param)
{
    if (!g_fmodUp)
        return false;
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
        FMOD::EventParameter *p = GetParameter(name);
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
        FMOD::EventParameter *p = GetParameter(name);
        if (p != 0)
        {
            if (p->getInfo((int *)&name, 0) == 0)
                return (int)name;
        }
    }
    return -1;
}

#pragma inline_depth(0)

// FUNCTION: 0x005C35F0
bool EclipsePrivate::CContentRenderer_FMOD::SetReverb(const ECBase::ECString *nameWString, float unused, float time)
{
    const ECBase::ECString &name = *nameWString;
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
void EclipsePrivate::CContentRenderer_FMOD::SetReverbPresets(ECBase::ECDynArray<ECBase::ECString> *namesArg)
{
    ECBase::ECDynArray<ECBase::ECString> &presets = *namesArg;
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

// From
// src/Audio/0x005C38F0_EclipsePrivate_CMusicThemeContent_FMOD_CMusicThemeContent_FMOD.cpp
// FUNCTION: 0x005C38F0
EclipsePrivate::CMusicThemeContent_FMOD::~CMusicThemeContent_FMOD()
{
    Stop(1);
    themeGroup = 0;
    FMOD::EventSystem *sys = g_fmodEventSystem;
    if (sys != 0)
    {
        ECBase::PoolCharString name = fevProjectName.ToNarrow();
        const char *p = name.c_str();
        FMOD::EventProject *project;
        FMOD_RESULT r = sys->getProject(p, &project);
        if (r == FMOD_OK)
            project->release();
    }
}

// From
// src/Audio/0x005C3A50_EclipsePrivate_CMusicThemeContent_FMOD_GetReturnToMainOnEnd.cpp
// FUNCTION: 0x005C3A50
inline bool EclipsePrivate::CMusicThemeContent_FMOD::GetReturnToMainOnEnd()
{
    return returnToMainOnEnd;
}

// From
// src/Audio/0x005C3A60_EclipsePrivate_CMusicThemeContent_FMOD_GetCurrentTrackName.cpp
// FUNCTION: 0x005C3A60
inline bool EclipsePrivate::CMusicThemeContent_FMOD::GetCurrentTrackName(ECBase::ECString *out)
{
    *out = currentTrack;
    return true;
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

// From
// src/Audio/0x005C3E60_EclipsePrivate_CMusicThemeContent_FMOD_UpdateVolumeAndPitch.cpp
// FUNCTION: 0x005C3E60
void EclipsePrivate::CMusicThemeContent_FMOD::UpdateVolumeAndPitch(float param_1)
{
    duckVolume = 1.0f;
    WStringMap<CategoryData *>::FindResult res = g_audioCategoryTable.Find(L"music");
    if (res.found)
    {
        CategoryData *data = res.it->second;
        duckVolume = data->duckVolume;
        duckPitch = data->duckPitch;
    }
    SetVolume(musicVolume);
    SetPitch(musicPitch);
    if (fadeInProgress < 1.0f && fadeInProgress > 0.0f)
    {
        int iVar = fadeInMs;
        if (iVar < 1)
        {
            fadeInProgress = 1.0f;
            return;
        }
        float t = (float)((double)iVar * 0.0010000000474974513);
        float r = param_1 / t + fadeInProgress;
        fadeInProgress = r;
        if (r > 1.0f)
        {
            fadeInProgress = 1.0f;
            return;
        }
        return;
    }
}

// FUNCTION: 0x005C3FC0 WStringMap<EclipsePrivate::CategoryData *>::ClearAndDeleteValues

// From src/Audio/0x005C4060_EclipsePrivate_CMusicThemeContent_FMOD_Restart.cpp
// FUNCTION: 0x005C4060
void EclipsePrivate::CMusicThemeContent_FMOD::Restart()
{
    if (HasProjectFileChanged())
    {
        pendingTrack = g_emptyString;
        pendingTheme = (fevProjectName + L'/') + themeGroupName;
        StopAllEvents(0);
        playState = 2;
        themeDelay = 0;
        pendingTrack = currentTrack;
        pendingReturnToMainOnEnd = 0;
    }
}

// FUNCTION: 0x005C4140
EclipsePrivate::ReverbChannelGroup *__cdecl CreateReverbChannelGroup(const ECBase::ECString &name, int index,
                                                                     EclipsePrivate::ReverbChannelGroup *parent,
                                                                     bool withDsp)
{
    EclipsePrivate::ReverbChannelGroup *group = new EclipsePrivate::ReverbChannelGroup();
    {
        EclipsePrivate::ReverbChannelGroup *entry = group;
        ECBase::PoolCharString s = const_cast<ECBase::ECString &>(name).ToNarrow();
        if (group->CreateGroupAndDSP(s.c_str(), index, parent, 0))
        {
            EclipsePrivate::g_reverbChannelGroups.push_back(entry);
            return group;
        }
        delete group;
        return 0;
    }
}

// FUNCTION: 0x00ACFFA0 `dynamic initializer for 'g_audioCategoryTable''
// FUNCTION: 0x00AD62A0 `dynamic atexit destructor for 'g_audioCategoryTable''
WStringMap<EclipsePrivate::CategoryData *> g_audioCategoryTable(0);

// FUNCTION: 0x005C4260
bool EclipsePrivate::CContentRenderer_FMOD::GetProjectEventNames(ECBase::ECString *projectName, std::vector<ECBase::ECString> *out)
{
    const ECBase::ECString *project = projectName;
    std::vector<ECBase::ECString> *names = out;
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

// From
// src/Audio/0x005C4680_EclipsePrivate_CMusicThemeContent_FMOD_CMusicThemeContent_FMOD.cpp
// FUNCTION: 0x005C4680
EclipsePrivate::CMusicThemeContent_FMOD::CMusicThemeContent_FMOD() : syncPointTimes(0)
{
    musicStateValue = 0.0f;
    currentEvent = 0;
    mainEvent = 0;
    duckVolume = 1.0f;
    combatEvent = 0;
    musicVolume = 1.0f;
    previousEvent = 0;
    deathEvent = 0;
    duckPitch = 0.0f;
    stingerEvent = 0;
    musicPitch = 0.0f;
    themeGroup = 0;
    stingerGroup = 0;
    playState = 0;
    themeDelay = 0;
    fadeInProgress = 1.0f;
    fadeInMs = 0;
    combatFadeInMs = 0;
    mainFadeInMs = 0;
    returnToMainOnEnd = 0;
    pendingReturnToMainOnEnd = 0;
    fromMainStinger = 0;
    toMainStinger = 0;
    eventProject = 0;
    switchPositionMs = 0;
}

// From
// src/Audio/0x005C47D0_EclipsePrivate_CMusicThemeContent_FMOD_CollectSyncPoints.cpp
// FUNCTION: 0x005C47D0
bool EclipsePrivate::CMusicThemeContent_FMOD::CollectSyncPoints(FMOD::ChannelGroup *group)
{
    int numChannels;
    struct Locals
    {
        int numGroups;
        FMOD::Channel *channel;
        FMOD_SYNCPOINT *point;
        unsigned int value;
        FMOD::ChannelGroup *g;
    } local;
    int numSyncPoints;
    FMOD::Sound *sound;
    int i;

    if (group == 0)
        return false;
    if (((FMOD::ChannelGroup *)group)->getNumChannels(&numChannels) != 0)
        return false;
    for (i = 0; i < numChannels; ++i)
    {
        if (((FMOD::ChannelGroup *)group)->getChannel(i, &local.channel) == 0 && local.channel != 0)
        {
            int r = ((FMOD::Channel *)local.channel)->getCurrentSound(&sound);
            numSyncPoints = 0;
            if (r != 0)
                return false;
            if (((FMOD::Sound *)sound)->getNumSyncPoints(&numSyncPoints) != 0)
                return false;
            for (i = 0; i < numSyncPoints; ++i)
            {
                ((FMOD::Sound *)sound)->getSyncPoint(i, &local.point);
                ((FMOD::Sound *)sound)->getSyncPointInfo(local.point, 0, 0, &local.value, FMOD_TIMEUNIT_MS);
                syncPointTimes.push_back(local.value);
            }
            return true;
        }
    }
    if (((FMOD::ChannelGroup *)group)->getNumGroups(&local.numGroups) != 0)
        return false;
    for (i = 0; i < local.numGroups; ++i)
    {
        if (((FMOD::ChannelGroup *)group)->getGroup(i, &local.g) == 0 && local.g != 0)
            return CollectSyncPoints(local.g);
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

// FUNCTION: 0x005C4B10
void EclipsePrivate::CMusicThemeContent_FMOD::Update(float dt, bool mode)
{
    static const float s_trackWaitSeconds = 12.0f;

    UpdateVolumeAndPitch(dt);
    FMOD_EVENT_STATE state;
    switch (playState)
    {
    case 3:
        if (stingerEvent != 0)
        {
            stingerEvent->getState(&state);
            if (state & FMOD_EVENT_STATE_LOADING)
                return;
        }
        if (currentEvent != 0)
        {
            currentEvent->start();
            LogMusicWarning(L"Music failed to start");
        }
        waitTimer = 0.0f;
        playState = 4;
        return;

    case 4:
        if (currentEvent != 0)
        {
            currentEvent->getState(&state);
            if (state & FMOD_EVENT_STATE_LOADING)
            {
                waitTimer += dt;
                if (waitTimer < s_trackWaitSeconds)
                    return;
                waitTimer = 0.0f;
            }
            if (!(state & FMOD_EVENT_STATE_CHANNELSACTIVE))
            {
                if (pendingTrack != L"")
                {
                    if (pendingTrack == currentTrack)
                    {
                        pendingTrack.Assign(L"");
                    }
                    else
                    {
                        currentEvent->setPaused(false);
                        currentEvent->stop(true);
                        stingerEvent->setPaused(false);
                        stingerEvent->stop(true);
                        currentEvent = previousEvent;
                        currentTrack = previousTrack;
                        playState = 8;
                        return;
                    }
                }
                waitTimer += dt;
                if (waitTimer < s_trackWaitSeconds)
                    return;
                waitTimer = 0.0f;
                stingerEvent->stop(false);
            }
            syncPositionMs = 0;
            if ((currentTrack == L"main" || currentTrack == L"combat") &&
                (previousTrack == L"main" || previousTrack == L"combat") && (!mode || previousTrack != L"combat"))
            {
                unsigned int pos = 0;
                if (previousEvent != 0 && IsMusicEventPlaying(previousEvent, false))
                {
                    FMOD::ChannelGroup *group;
                    if (previousEvent->getChannelGroup(&group) == FMOD_OK)
                    {
                        GetChannelGroupPositionMs(group, &pos);
                    }
                }
                syncPositionMs = pos;
                if (pos > 0)
                    syncPositionMs = pos + 400;
                ECBase::ECDynArray<unsigned int> &syncPoints = syncPointTimes;
                syncPoints.Clear(false);
                FMOD::ChannelGroup *curGroup;
                FMOD_RESULT res = currentEvent->getChannelGroup(&curGroup);
                if (syncPositionMs > 0)
                {
                    if (res == FMOD_OK)
                    {
                        CollectSyncPoints(curGroup);
                        unsigned int count = syncPoints.size();
                        for (unsigned int i = 0; i < count; ++i)
                        {
                            if (*syncPoints.At(i) > pos + 400)
                            {
                                if (*syncPoints.At(i) - pos < 15000)
                                {
                                    syncPositionMs = *syncPoints.At(i);
                                }
                                break;
                            }
                        }
                    }
                    if (syncPositionMs > 0)
                    {
                        FMOD::ChannelGroup *g;
                        currentEvent->getChannelGroup(&g);
                        SetChannelGroupPositionMs(g, syncPositionMs);
                    }
                }
            }
        }
        waitTimer = 0.0f;
        previousPositionMs = 0;
        switchPositionMs = 0;
        playState = 5;
        return;

    case 5:
        if (currentEvent != 0)
        {
            currentEvent->getState(&state);
            if (state & FMOD_EVENT_STATE_LOADING)
            {
                waitTimer += dt;
                if (waitTimer < s_trackWaitSeconds)
                    return;
                waitTimer = 0.0f;
            }
            if (previousEvent != 0 && syncPositionMs > 0)
            {
                unsigned int pos = 0;
                FMOD::ChannelGroup *group;
                previousEvent->getChannelGroup(&group);
                if (GetChannelGroupPositionMs(group, &pos) && previousPositionMs < pos)
                {
                    previousPositionMs = pos;
                    if (pos < syncPositionMs && syncPositionMs - pos < 15000)
                    {
                        waitTimer += dt;
                        if (waitTimer < s_trackWaitSeconds)
                            return;
                        waitTimer = 0.0f;
                    }
                }
            }
            if (previousEvent != 0)
            {
                if (IsMusicEventPlaying(previousEvent, false))
                {
                    if (stingerEvent != 0)
                    {
                        SetEventReverbInstance(stingerEvent, -1);
                        stingerEvent->setPaused(false);
                        if (mode)
                            stingerEvent->stop(false);
                    }
                }
                else
                {
                    if (stingerEvent != 0)
                        stingerEvent->stop(false);
                }
            }
            fadeInProgress = 0.0001f;
            UpdateVolumeAndPitch(0.0f);
            SetEventReverbInstance(currentEvent, -1);
            currentEvent->setPaused(false);
            FMOD::ChannelGroup *group;
            if (currentEvent->getChannelGroup(&group) == FMOD_OK)
            {
                GetChannelGroupPositionMs(group, (unsigned int *)&switchPositionMs);
            }
        }
        waitTimer = 0.0f;
        playState = 6;
        return;

    case 6:
        fadeInProgress = 0.0001f;
        UpdateVolumeAndPitch(0.0f);
        if (currentEvent != 0)
        {
            FMOD::ChannelGroup *group;
            unsigned int pos = 0;
            if (currentEvent->getChannelGroup(&group) == FMOD_OK && GetChannelGroupPositionMs(group, &pos) &&
                (unsigned int)switchPositionMs >= pos)
            {
                waitTimer += dt;
                if (waitTimer < s_trackWaitSeconds)
                    return;
                waitTimer = 0.0f;
            }
        }
        if (previousEvent != 0)
            previousEvent->stop(false);
        playState = 7;
        return;

    case 7:
        if (stingerEvent != 0)
        {
            if (IsMusicEventPlaying(stingerEvent, false))
                return;
            stingerEvent->stop(false);
            stingerEvent = 0;
        }
        playState = 8;
        return;

    case 9:
        --themeDelay;
        if (themeDelay > 0)
            return;
        StopAllEvents(false);
        playState = 2;
        return;

    case 2:
        if (stingerEvent != 0 && IsMusicEventPlaying(stingerEvent, false))
            return;
        if (currentEvent != 0 && IsMusicEventPlaying(currentEvent, false))
            return;
        if (previousEvent != 0 && IsMusicEventPlaying(previousEvent, false))
            return;
        if (themeGroup != 0)
        {
            stingerGroup = 0;
            previousEvent = 0;
            deathEvent = 0;
            mainEvent = 0;
            combatEvent = 0;
            currentEvent = 0;
            stingerEvent = 0;
            themeGroup = 0;
            fromMainStinger = 0;
            toMainStinger = 0;
        }
        currentTheme.Assign(L"");
        playState = 1;
        LoadTheme();
        return;

    case 1:
    case 8:
        if (returnToMainOnEnd && currentEvent != 0 && !IsMusicEventPlaying(currentEvent, true))
        {
            if (pendingTrack.size() == 0)
                pendingTrack.Assign(L"main");
            returnToMainOnEnd = false;
            currentEvent->stop(false);
            currentEvent = 0;
        }
        if (pendingTrack.size() != 0 && !returnToMainOnEnd)
        {
            SwitchTrack(&pendingTrack);
            pendingTrack.Assign(L"");
            pendingReturnToMainOnEnd = false;
        }
        break;
    }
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
EclipsePrivate::CContent *EclipsePrivate::CContentRenderer::CreateContent()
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

void EclipsePrivate::CContentRenderer::GetMemoryStats(int *, int *)
{
}

bool EclipsePrivate::CContentRenderer::GetCPUUsage(float *, float *, float *, float *)
{
    return false;
}

void EclipsePrivate::CContentRenderer::GetCategoryDebugText(ECBase::ECString *)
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

bool EclipsePrivate::CContentRenderer::GetProjectEventNames(ECBase::ECString *, std::vector<ECBase::ECString> *)
{
    return false;
}

bool EclipsePrivate::CContentRenderer::GetReverbDebugText(ECBase::ECString *)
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

bool EclipsePrivate::CContentRenderer::SetReverb(const ECBase::ECString *, float, float)
{
    return false;
}

void EclipsePrivate::CContentRenderer::SetReverbPresets(ECBase::ECDynArray<ECBase::ECString> *)
{
}

bool EclipsePrivate::CContentRenderer::StopEvent(FMOD::Event *)
{
    return false;
}

void EclipsePrivate::CContentRenderer::Update(float)
{
}


void *F_CALLBACK FMODMemoryReallocCallback(void *ptr, unsigned int size, FMOD_MEMORY_TYPE type);

void F_CALLBACK FMODMemoryFreeCallback(void *ptr, FMOD_MEMORY_TYPE type);

FMOD_RESULT F_CALLBACK FMODFileOpenCallback(const char *name, int unicode, unsigned int *filesize, void **handle,
                                            void **userdata);

FMOD_RESULT F_CALLBACK FMODFileCloseCallback(void *handle, void *userdata);

FMOD_RESULT F_CALLBACK FMODFileReadCallback(void *handle, void *buffer, unsigned int sizebytes, unsigned int *bytesread,
                                            void *userdata);

FMOD_RESULT F_CALLBACK FMODFileSeekCallback(void *handle, unsigned int pos, void *userdata);

extern FMOD::System *g_fmodSystem;

namespace EclipsePrivate
{
class ReverbChannelGroup;

}

EclipsePrivate::ReverbChannelGroup *__cdecl CreateReverbChannelGroup(const ECBase::ECString &, int,
                                                                     EclipsePrivate::ReverbChannelGroup *, bool);


#define LOG(line, message)                                                                                             \
    if (!IsLogSuppressed() && EngineServices::Get())                                                                   \
    ECLog::Log(EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", line, 0x15, message)

// FUNCTION: 0x005C54B0
bool EclipsePrivate::CContentRenderer_FMOD::Init(Settings *settings, bool flag, void *extra)
{
    void *output = extra;
    FMOD_Memory_Initialize(0, 0, FMODMemoryAllocCallback, FMODMemoryReallocCallback, FMODMemoryFreeCallback,
                           (FMOD_MEMORY_TYPE)0x100000);
    FMOD::EventSystem_Create(&g_fmodEventSystem);
    if (!g_fmodEventSystem)
    {
        LOG(0x1eb, L"Retrieving FMOD event system failure");
        return false;
    }
    g_fmodEventSystem->getSystemObject(&g_fmodSystem);
    if (!g_fmodSystem)
    {
        LOG(0x1f4, L"Retrieving FMOD interface failure");
        return false;
    }
    unsigned version;
    g_fmodEventSystem->getVersion(&version);
    if (version < 0x42401)
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", 0x200, 0x15,
                       L"Error! You are using an old version of FMOD %08x. This "
                       L"program requires %08x\n",
                       version, 0x42401);
    }
    FMOD_CAPS caps;
    FMOD_SPEAKERMODE speaker = FMOD_SPEAKERMODE_STEREO;
    FMOD_RESULT result = g_fmodSystem->getDriverCaps(0, &caps, 0, 0, &speaker);
    if (settings->forceStereo)
        speaker = FMOD_SPEAKERMODE_STEREO;
    if (result == FMOD_OK)
    {
        if (speaker == FMOD_SPEAKERMODE_7POINT1 && settings->limitSurroundTo51)
            speaker = FMOD_SPEAKERMODE_5POINT1;
        if (g_fmodSystem->setSpeakerMode(speaker) == FMOD_OK)
            unk40 = speaker;
        ECBase::ECString name("Invalid");
        GetSpeakerModeName(&name);
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", 0x222, 0x15,
                       L"Speaker mode: %ls", name.c_str());
        if (caps & FMOD_CAPS_HARDWARE_EMULATED)
        {
            g_fmodSystem->setDSPBufferSize(0x400, 10);
            LOG(0x228, L"Sound hardware emulated! There can be some latency issues!");
        }
    }
    char driver[256];
    if (g_fmodSystem->getDriverInfo(0, driver, 256, 0) == FMOD_OK)
    {
        if (strstr(driver, "SigmaTel"))
            g_fmodSystem->setSoftwareFormat(48000, FMOD_SOUND_FORMAT_PCMFLOAT, 0, 0, FMOD_DSP_RESAMPLER_LINEAR);
        else if (settings->usePcm16SoftwareOutput)
            g_fmodSystem->setSoftwareFormat(48000, FMOD_SOUND_FORMAT_PCM16, 0, 0, FMOD_DSP_RESAMPLER_CUBIC);
    }
    g_fmodSystem->setSoftwareChannels(settings->softwareChannels);
    g_fmodEventSystem->setPluginPath(0);
    if (settings->streamBufferBytes >= 0x2000)
        g_fmodSystem->setStreamBufferSize(settings->streamBufferBytes, FMOD_TIMEUNIT_RAWBYTES);
    FMOD_ADVANCEDSETTINGS advanced;
    memset(&advanced, 0, sizeof(advanced));
    advanced.cbsize = sizeof(advanced);
    advanced.maxADPCMcodecs = settings->maxAdpcmCodecs;
    advanced.maxMPEGcodecs = settings->maxMpegCodecs;
    advanced.eventqueuesize = 0x400;
    advanced.defaultDecodeBufferSize = 0xc80;
    g_fmodSystem->setAdvancedSettings(&advanced);
    if (g_fmodSystem->setOutput(FMOD_OUTPUTTYPE_DSOUND) != FMOD_OK)
        output = 0;
    result = g_fmodEventSystem->init(settings->maxEventChannels,
                                     FMOD_INIT_SOFTWARE_OCCLUSION | FMOD_INIT_VOL0_BECOMES_VIRTUAL, output,
                                     FMOD_EVENT_INIT_NORMAL);
    if (result == FMOD_ERR_OUTPUT_ALLOCATED)
    {
        g_fmodSystem->setSoftwareFormat(48000, FMOD_SOUND_FORMAT_PCM16, 0, 0, FMOD_DSP_RESAMPLER_LINEAR);
        result = g_fmodEventSystem->init(settings->maxEventChannels, FMOD_INIT_SOFTWARE_OCCLUSION, output,
                                         FMOD_EVENT_INIT_NORMAL);
        if (result == FMOD_ERR_OUTPUT_ALLOCATED)
        {
            g_fmodSystem->setSpeakerMode(FMOD_SPEAKERMODE_STEREO);
            unk40 = FMOD_SPEAKERMODE_STEREO;
            result = g_fmodEventSystem->init(settings->maxEventChannels, FMOD_INIT_SOFTWARE_OCCLUSION, output,
                                             FMOD_EVENT_INIT_NORMAL);
        }
    }
    if (result == FMOD_OK)
    {
        EclipsePrivate::ReverbChannelGroup *a = CreateReverbChannelGroup(L"0_master", 0, 0, false);
        if (a)
        {
            EclipsePrivate::ReverbChannelGroup *b = CreateReverbChannelGroup(L"1_masterDSP", 1, a, true);
            if (b)
                for (int i = 0; i < 2; ++i)
                {
                    ECBase::ECString name;
                    ECBase::ECString::Format(&name, L"%d_slaveDSP", i);
                    CreateReverbChannelGroup(name, i + 2, b, true);
                }
        }
        g_fmodUp = true;
    }
    g_fmodSystem->setFileSystem(FMODFileOpenCallback, FMODFileCloseCallback, FMODFileReadCallback, FMODFileSeekCallback,
                                -1);
    unk9C = flag;
    LoadAudioCategories();
    s_initThreadId = GetCurrentThreadId();
    return true;
}
