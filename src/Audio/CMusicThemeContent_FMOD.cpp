#include <string.h>

#include "EclipsePrivate/CMusicThemeContent_FMOD.h"
#include "EclipsePrivate/CategoryData.h"
#include "ECResMan/ResMan.h"

// These VC8 instantiations are called out of line in the executable (the array
// at +0x14C is an ECDynArray<void*>).
extern template __declspec(noinline) std::vector<void *>::vector(std::vector<void *>::size_type);
extern template __declspec(noinline) void std::vector<void *>::push_back(void *const &);
extern template __declspec(noinline) __declspec(nothrow) void std::vector<void *>::_Tidy();

extern const wchar_t DAT_00adef14[];
extern const wchar_t DAT_00afed2c[];
__forceinline void Normalize(ECBase::ECString &path, const ECBase::ECString &from, const ECBase::ECString &to)
{
    path.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

bool GetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int *positionMs);
extern FMOD::EventSystem *g_fmodEventSystem;
extern ECBase::ECString g_emptyString;

#include <stddef.h>
namespace
{
typedef EclipsePrivate::CMusicThemeContent_FMOD StdLayoutClass0;
typedef char StdOffset0_unk04[offsetof(StdLayoutClass0, unk04) == 0x4 ? 1 : -1];
typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, unk20) == 0x20 ? 1 : -1];
typedef char StdOffset0_unk24[offsetof(StdLayoutClass0, unk24) == 0x24 ? 1 : -1];
typedef char StdOffset0_unk28[offsetof(StdLayoutClass0, unk28) == 0x28 ? 1 : -1];
typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];
typedef char StdOffset0_unk30[offsetof(StdLayoutClass0, unk30) == 0x30 ? 1 : -1];
typedef char StdOffset0_unk34[offsetof(StdLayoutClass0, unk34) == 0x34 ? 1 : -1];
typedef char StdOffset0_unk38[offsetof(StdLayoutClass0, unk38) == 0x38 ? 1 : -1];
typedef char StdOffset0_unk3C[offsetof(StdLayoutClass0, unk3C) == 0x3C ? 1 : -1];
typedef char StdOffset0_unk40[offsetof(StdLayoutClass0, unk40) == 0x40 ? 1 : -1];
typedef char StdOffset0_unk44[offsetof(StdLayoutClass0, unk44) == 0x44 ? 1 : -1];
typedef char StdOffset0_unk48[offsetof(StdLayoutClass0, unk48) == 0x48 ? 1 : -1];
typedef char StdOffset0_unk4C[offsetof(StdLayoutClass0, unk4C) == 0x4C ? 1 : -1];
typedef char StdOffset0_unk68[offsetof(StdLayoutClass0, unk68) == 0x68 ? 1 : -1];
typedef char StdOffset0_unk84[offsetof(StdLayoutClass0, unk84) == 0x84 ? 1 : -1];
typedef char StdOffset0_unkA0[offsetof(StdLayoutClass0, unkA0) == 0xA0 ? 1 : -1];
typedef char StdOffset0_unkBC[offsetof(StdLayoutClass0, unkBC) == 0xBC ? 1 : -1];
typedef char StdOffset0_unkD8[offsetof(StdLayoutClass0, unkD8) == 0xD8 ? 1 : -1];
typedef char StdOffset0_unkF4[offsetof(StdLayoutClass0, unkF4) == 0xF4 ? 1 : -1];
typedef char StdOffset0_unk110[offsetof(StdLayoutClass0, unk110) == 0x110 ? 1 : -1];
typedef char StdOffset0_unk114[offsetof(StdLayoutClass0, unk114) == 0x114 ? 1 : -1];
typedef char StdOffset0_unk118[offsetof(StdLayoutClass0, unk118) == 0x118 ? 1 : -1];
typedef char StdOffset0_unk11C[offsetof(StdLayoutClass0, unk11C) == 0x11C ? 1 : -1];
typedef char StdOffset0_unk120[offsetof(StdLayoutClass0, unk120) == 0x120 ? 1 : -1];
typedef char StdOffset0_unk124[offsetof(StdLayoutClass0, unk124) == 0x124 ? 1 : -1];
typedef char StdOffset0_unk128[offsetof(StdLayoutClass0, unk128) == 0x128 ? 1 : -1];
typedef char StdOffset0_pad_012C[offsetof(StdLayoutClass0, pad_012C) == 0x12C ? 1 : -1];
typedef char StdOffset0_unk138[offsetof(StdLayoutClass0, unk138) == 0x138 ? 1 : -1];
typedef char StdOffset0_unk13C[offsetof(StdLayoutClass0, unk13C) == 0x13C ? 1 : -1];
typedef char StdOffset0_unk140[offsetof(StdLayoutClass0, unk140) == 0x140 ? 1 : -1];
typedef char StdOffset0_unk144[offsetof(StdLayoutClass0, unk144) == 0x144 ? 1 : -1];
typedef char StdOffset0_unk148[offsetof(StdLayoutClass0, unk148) == 0x148 ? 1 : -1];
typedef char StdOffset0_unk14C[offsetof(StdLayoutClass0, unk14C) == 0x14C ? 1 : -1];
typedef char StdOffset0_unk15C[offsetof(StdLayoutClass0, unk15C) == 0x15C ? 1 : -1];
typedef char StdOffset0_unk15D[offsetof(StdLayoutClass0, unk15D) == 0x15D ? 1 : -1];
} // namespace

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

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

bool SetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int positionMs);

static __forceinline void LogMusicWarning(const ECBase::ECString &)
{
}

// From src/Audio/0x005BFDF0_EclipsePrivate_CMusicThemeContent_FMOD_SetTrack.cpp
// FUNCTION: 0x005BFDF0
bool EclipsePrivate::CMusicThemeContent_FMOD::SetTrack(ECBase::ECString *name, bool p2, bool p3)
{
    if (unkD8 == DAT_00adef14 && unkA0 == *name && unk128 == 8)
        return true;
    if (p3 || *name == DAT_00afed2c)
        unk15C = 0;
    unkD8 = *name;
    unk15D = p2;
    return true;
}

// From src/Audio/0x005BFE60_IsMusicEventPlaying.cpp
// FUNCTION: 0x005BFE60
bool EclipsePrivate::CMusicThemeContent_FMOD::IsMusicEventPlaying(void *event, bool needChannels)
{
    if (event == 0)
        return false;
    int res = ((FMOD::Event *)event)->getState((unsigned *)&event);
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
void EclipsePrivate::CMusicThemeContent_FMOD::StopMusicEvent(void *event, bool immediate)
{
    if (event != 0)
    {
        ((FMOD::Event *)event)->setPaused(false);
        ((FMOD::Event *)event)->stop(immediate);
    }
}

// From
// src/Audio/0x005BFEC0_EclipsePrivate_CMusicThemeContent_FMOD_StopAllEvents.cpp
// FUNCTION: 0x005BFEC0
void EclipsePrivate::CMusicThemeContent_FMOD::StopAllEvents(bool param_1)
{
    StopMusicEvent(unk44, param_1);
    StopMusicEvent(unk2C, param_1);
    StopMusicEvent(unk30, param_1);
    StopMusicEvent(unk38, param_1);
    StopMusicEvent(unk34, param_1);
    StopMusicEvent(unk3C, param_1);
    StopMusicEvent(unk40, param_1);
}

// From
// src/Audio/0x005BFF20_EclipsePrivate_CMusicThemeContent_FMOD_SetPaused.cpp
// FUNCTION: 0x005BFF20
void EclipsePrivate::CMusicThemeContent_FMOD::SetPaused(bool paused)
{
    if (unk2C != 0)
        ((FMOD::Event *)(unk2C))->setPaused(paused);
    if (unk30 != 0)
        ((FMOD::Event *)(unk30))->setPaused(paused);
    if (unk34 != 0)
        ((FMOD::Event *)(unk34))->setPaused(paused);
    if (unk38 != 0)
        ((FMOD::Event *)(unk38))->setPaused(paused);
}

// From src/Audio/0x005BFF70_SetMusicEventVolume.cpp
// FUNCTION: 0x005BFF70
void EclipsePrivate::CMusicThemeContent_FMOD::SetMusicEventVolume(void *event, float volume)
{
    if (event != 0)
    {
        float cur = 1.0f;
        if (((FMOD::Event *)event)->getVolume(&cur) == 0 && cur != volume)
        {
            ((FMOD::Event *)event)->setVolume(volume);
        }
    }
}

// From
// src/Audio/0x005BFFC0_EclipsePrivate_CMusicThemeContent_FMOD_SetVolume.cpp
// FUNCTION: 0x005BFFC0
void EclipsePrivate::CMusicThemeContent_FMOD::SetVolume(float volume)
{
    unk114 = volume;
    float s;
    double v = volume * unk110;
    volume = (float)v;
    s = (float)(v * unk138);
    SetMusicEventVolume(unk44, s);
    SetMusicEventVolume(unk48, volume);
    SetMusicEventVolume(unk34, volume);
    SetMusicEventVolume(unk38, volume);
    SetMusicEventVolume(unk3C, volume);
    SetMusicEventVolume(unk40, volume);
}

// From src/Audio/0x005C0060_SetMusicEventPitch.cpp
// FUNCTION: 0x005C0060
void EclipsePrivate::CMusicThemeContent_FMOD::SetMusicEventPitch(void *event, float pitch)
{
    if (event != 0)
    {
        float cur = 1.0f;
        if (((FMOD::Event *)event)->getPitch(&cur, FMOD_EVENT_PITCHUNITS_RAW) == 0 && cur != pitch)
        {
            ((FMOD::Event *)event)->setPitch(pitch, FMOD_EVENT_PITCHUNITS_RAW);
        }
    }
}

// From src/Audio/0x005C00B0_EclipsePrivate_CMusicThemeContent_FMOD_SetPitch.cpp
// FUNCTION: 0x005C00B0
void EclipsePrivate::CMusicThemeContent_FMOD::SetPitch(float pitch)
{
    unk11C = pitch;
    float p = pitch + unk118;
    SetMusicEventPitch(unk2C, p);
    SetMusicEventPitch(unk30, p);
    SetMusicEventPitch(unk34, p);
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
    int state = unk128;
    unk124 = value;
    if (state != 9 && state != 2)
    {
        SetMusicStateParameter(unk2C, value);
        SetMusicStateParameter(unk30, value);
        SetMusicStateParameter(unk34, value);
    }
    return true;
}

// From
// src/Audio/0x005C01B0_EclipsePrivate_CMusicThemeContent_FMOD_IsPlaying.cpp
// FUNCTION: 0x005C01B0
bool EclipsePrivate::CMusicThemeContent_FMOD::IsPlaying(bool needChannels)
{
    if (unk128 == 1)
    {
        return false;
    }
    if (IsMusicEventPlaying(unk44, needChannels))
    {
        return true;
    }
    return IsMusicEventPlaying(unk48, needChannels) ? true : false;
}

// From
// src/Audio/0x005C0200_EclipsePrivate_CMusicThemeContent_FMOD_HasTrackEnded.cpp
// FUNCTION: 0x005C0200
bool EclipsePrivate::CMusicThemeContent_FMOD::HasTrackEnded()
{
    if (unk128 != 8)
        return false;
    if (unk44 != 0)
    {
        unsigned int state;
        if (unk44->getState(&state) == 0 && (state & 0x10) != 0)
            return false;
    }
    if (unk48 != 0)
    {
        unsigned int state;
        if (unk48->getState(&state) == 0 && (state & 0x10) != 0)
            return false;
    }
    return true;
}

// From
// src/Audio/0x005C0D50_EclipsePrivate_CMusicThemeContent_FMOD_HasProjectFileChanged.cpp
// FUNCTION: 0x005C0D50
bool EclipsePrivate::CMusicThemeContent_FMOD::HasProjectFileChanged()
{
    if (unk4C.empty())
        return false;
    ECBase::ECString tmp = unk4C + L".fev";
    ECBase::ECString name(tmp);
    ECResMan::Manager()->ResolveFilePath(&name);
    return name != &unk04;
}

// From src/Audio/0x005C0E20_EclipsePrivate_CMusicThemeContent_FMOD_SetTheme.cpp
// FUNCTION: 0x005C0E20
bool EclipsePrivate::CMusicThemeContent_FMOD::SetTheme(const ECBase::ECString &name, int delay)
{
    ECBase::ECString copy(name);
    Normalize(copy, L"\\", L"/");
    if (unkF4 == copy)
        return true;
    if (unkBC == copy && unk128 != 1)
        return true;
    int idx = copy.Find(L"/", 0);
    if (idx < 0)
        return false;
    unk4C = copy.Left(idx);
    unk68 = copy.CheckedSubstring(idx + 1, 0xffffffff);
    unkD8.Assign(L"");
    unkF4 = copy;
    if (delay > 0)
    {
        unk120 = delay;
        unk128 = 9;
    }
    else
    {
        StopAllEvents(0);
        unk128 = 2;
        unk120 = 0;
    }
    return true;
}

// From src/Audio/0x005C1010_EclipsePrivate_CMusicThemeContent_FMOD_Stop.cpp
// FUNCTION: 0x005C1010
void EclipsePrivate::CMusicThemeContent_FMOD::Stop(int unused)
{
    StopAllEvents(0);
    unk128 = 1;
    unkD8.Assign(DAT_00adef14);
    unk120 = 0;
}

// VC8 reproduces the string temporary offsets with GetDebugText before the
// strict /GS methods. From
// src/Audio/0x005C13A0_EclipsePrivate_CMusicThemeContent_FMOD_GetDebugText.cpp
// FUNCTION: 0x005C13A0
void EclipsePrivate::CMusicThemeContent_FMOD::GetDebugText(ECBase::ECString *out)
{
    ECBase::ECString s;
    ECBase::ECString::Format(&s, L"Music theme= '%s', track= '%s' ", unkBC.c_str(), unkA0.c_str());
    out->append(s);
    if (!unkD8.empty())
    {
        ECBase::ECString::Format(&s, L"sw to track= '%s'", unkD8.c_str());
        out->append(s);
    }
    if (!unkF4.empty())
    {
        ECBase::ECString::Format(&s, L"sw to theme= '%s'", unkF4.c_str());
        out->append(s);
    }
    float musicState = -2.0f;
    out->append(L"(int = ");
    out->append(ECBase::ECString((long)unk128, 0));
    out->append(L")");
    if (unk44 != 0)
    {
        FMOD::EventParameter *p1;
        if (unk44->getParameter("music_state", &p1) == 0)
            ((FMOD::EventParameter *)p1)->getValue(&musicState);
        if (IsMusicEventPlaying(unk44, false))
        {
            float vol = -1.0f;
            FMOD::EventParameter *p2;
            if (unk44->getParameter("volume", &p2) == 0)
                ((FMOD::EventParameter *)p2)->getValue(&vol);
            ECBase::ECString::Format(&s, L" main fdin=%2.2f ", (double)vol);
            out->append(s);
            bool paused = true;
            unk44->getPaused(&paused);
            if (paused)
                out->append(L" (paused) ");
        }
    }
    if (unk48 != 0 && IsMusicEventPlaying(unk48, false))
    {
        float vol = -1.0f;
        FMOD::EventParameter *p3;
        if (unk48->getParameter("volume", &p3) == 0)
            ((FMOD::EventParameter *)p3)->getValue(&vol);
        ECBase::ECString::Format(&s, L" combat fdin=%2.2f ", (double)vol);
        out->append(s);
        bool paused = true;
        unk48->getPaused(&paused);
        if (paused)
            out->append(L" (paused) ");
    }
    if (unk38 != 0 && IsMusicEventPlaying((void *)unk38, false))
        out->append(L" playin sting main ");
    bool b3 = IsMusicEventPlaying(unk44, false);
    bool b4 = IsMusicEventPlaying(unk44, true);
    unsigned int pos = 1;
    bool starving = false;
    if (unk44 != 0)
    {
        FMOD::ChannelGroup *grp;
        if (unk44->getChannelGroup(&grp) == 0)
            GetChannelGroupPositionMs(grp, &pos);
        unsigned int st;
        if (unk44->getState(&st) == 0 && (st & 0x40))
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

// FUNCTION: 0x005C27A0
bool EclipsePrivate::CMusicThemeContent_FMOD::LoadTheme()
{
    FMOD::EventSystem *__restrict system = g_fmodEventSystem;
    ECBase::PoolCharString projectName = unk4C.ToNarrow();
    const char *projectNameStr = projectName.c_str();
    ECBase::ECString fileName = unk4C + L".fev";
    ECBase::PoolCharString fileNameA = fileName.ToNarrow();
    const char *fileNameStr = fileNameA.c_str();
    ECBase::ECString path(fileName);
    ECResMan::Manager()->ResolveFilePath(&path);

    FMOD::EventProject *project = 0;
    FMOD_RESULT res = system->getProject(projectNameStr, &project);
    if ((res == FMOD_OK && project != unk20) || (path != &unk04))
    {
        if (res == FMOD_OK && project != 0)
        {
            project->release();
            project = 0;
        }
        unk20 = 0;
        unk04 = g_emptyString;
    }

    if (unk20 == 0)
    {
        project = 0;
        res = system->getProject(projectNameStr, &project);
        if (res != FMOD_OK)
        {
            res = system->load(fileNameStr, 0, &project);
            if (res != FMOD_OK)
            {
                unkF4.Assign(L"");
                return false;
            }
            FMOD::EventGroup *precache;
            res = project->getGroup("_stingerprecache", false, &precache);
            if (res == FMOD_OK)
            {
                precache->loadEventData(FMOD_EVENT_RESOURCE_SAMPLES, FMOD_EVENT_DEFAULT);
            }
            unk20 = project;
            unk04 = path;
        }
        else
        {
            unkF4.Assign(L"");
            return false;
        }
    }
    ECBase::PoolCharString groupName = unk68.ToNarrow();
    const char *groupNameStr = groupName.c_str();
    unkA0.Assign(L"");
    res = unk20->getGroup(groupNameStr, false, &unk24);
    if (res != FMOD_OK)
    {
        unk24 = 0;
        unkF4.Assign(L"");
        return false;
    }

    unkBC = unkF4;
    unkF4.Assign(L"");
    unk128 = 1;

    if (unk2C == 0)
    {
        if (unk24->getEvent("main", FMOD_EVENT_NONBLOCKING, &unk2C) == FMOD_OK)
        {
            float val = -60.0f;
            unk2C->setPropertyByIndex(0x22, &val, true);
            unk2C->getPropertyByIndex(3, &unk11C, false);
            unk2C->getPropertyByIndex(0x24, &unk144, true);
            int zero = 0;
            unk2C->setPropertyByIndex(0x24, &zero, true);
        }
    }

    if (unk30 == 0)
    {
        if (unk24->getEvent("combat", FMOD_EVENT_NONBLOCKING, &unk30) == FMOD_OK)
        {
            float val = -60.0f;
            unk30->setPropertyByIndex(0x22, &val, true);
            unk30->getPropertyByIndex(0x24, &unk140, true);
            int zero = 0;
            unk30->setPropertyByIndex(0x24, &zero, true);
        }
    }

    res = unk24->getGroup("stingers", true, &unk28);
    if (res == FMOD_OK)
    {
        if (unk28->getEvent("from_main", FMOD_EVENT_NONBLOCKING, &unk3C) == FMOD_OK)
        {
            unk3C->setPaused(true);
            if (unk3C->start() != FMOD_OK)
            {
                unk3C = 0;
            }
        }
        res = unk28->getEvent("to_main", FMOD_EVENT_NONBLOCKING, &unk40);
        if (res == FMOD_OK)
        {
            unk40->setPaused(true);
            res = unk40->start();
            if (res != FMOD_OK)
            {
                unk40 = 0;
            }
        }
    }

    SetMusicState(unk124);
    unk148 = 0;
    unk15C = false;
    return true;
}

// FUNCTION: 0x005C2D00
bool EclipsePrivate::CMusicThemeContent_FMOD::SwitchTrack(ECBase::ECString *name)
{
    bool flag = false;
    if (!(unkA0 != name))
        return false;

    unk15C = false;
    if (*name == L"death")
    {
        if (unk34 == 0)
        {
            if (unk24 == 0)
                return false;
            if (unk24->getEvent("death", FMOD_EVENT_NONBLOCKING, &unk34) != FMOD_OK)
                return false;
            float val = -60.0f;
            unk34->setPropertyByIndex(0x22, &val, true);
            SetMusicStateParameter(unk34, unk124);
        }
        flag = true;
        unk48 = unk44;
        unk44 = unk34;
    }
    else if (*name == L"combat")
    {
        if (unk30 == 0)
            return false;
        flag = true;
        unk48 = unk44;
        unk44 = unk30;
        unk13C = unk140;
    }
    else if (*name == L"main")
    {
        if (unkA0 == "combat")
            flag = true;
        unk48 = unk44;
        unk44 = unk2C;
        unk13C = unk144;
    }
    else
    {
        ECBase::PoolCharString narrow = name->ToNarrow();
        const char *narrowStr = narrow.c_str();
        FMOD::Event *ev;
        if (unk24 != 0 && unk24->getEvent(narrowStr, FMOD_EVENT_NONBLOCKING, &ev) == FMOD_OK)
        {
            float val = -60.0f;
            ev->setPropertyByIndex(0x22, &val, true);
            SetMusicStateParameter(ev, unk124);
            unk48 = unk44;
            unk44 = ev;
            unk13C = unk144;
            unk15C = unk15D;
        }
        else
        {
            return false;
        }
    }

    unk84 = unkA0;
    unkA0 = *name;
    if (unk44 == 0)
        return false;

    if (unk28 == 0)
    {
        if (unk48 != 0 && IsMusicEventPlaying(unk48, false))
            unk24->getGroup("stingers", true, &unk28);
    }

    if (unk28 != 0 && unk48 != 0 && flag)
    {
        if (unk38 != 0)
            unk38->stop(true);
        unk38 = 0;
        if (*name == L"combat")
        {
            unk38 = unk3C;
        }
        else if (*name == L"main")
        {
            unk38 = unk40;
        }
        else if (*name == L"death")
        {
            unk28->getEvent("to_death", FMOD_EVENT_NONBLOCKING, &unk38);
        }
        if (unk38 != 0)
        {
            float val = -60.0f;
            unk38->setPropertyByIndex(0x22, &val, true);
            unk38->setPaused(true);
            unk38->start();
            SetEventReverbInstance(unk38, -1);
        }
    }

    unk44->setPaused(true);
    unk138 = 1.0f;
    unk128 = 3;
    return true;
}

// From
// src/Audio/0x005C38F0_EclipsePrivate_CMusicThemeContent_FMOD_CMusicThemeContent_FMOD.cpp
// FUNCTION: 0x005C38F0
EclipsePrivate::CMusicThemeContent_FMOD::~CMusicThemeContent_FMOD()
{
    Stop(1);
    unk24 = 0;
    FMOD::EventSystem *sys = g_fmodEventSystem;
    if (sys != 0)
    {
        ECBase::PoolCharString name = unk4C.ToNarrow();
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
bool EclipsePrivate::CMusicThemeContent_FMOD::GetReturnToMainOnEnd()
{
    return unk15C;
}

// From
// src/Audio/0x005C3A60_EclipsePrivate_CMusicThemeContent_FMOD_GetCurrentTrackName.cpp
// FUNCTION: 0x005C3A60
bool EclipsePrivate::CMusicThemeContent_FMOD::GetCurrentTrackName(ECBase::ECString *out)
{
    *out = unkA0;
    return true;
}

// From
// src/Audio/0x005C3E60_EclipsePrivate_CMusicThemeContent_FMOD_UpdateVolumeAndPitch.cpp
// FUNCTION: 0x005C3E60
void EclipsePrivate::CMusicThemeContent_FMOD::UpdateVolumeAndPitch(float param_1)
{
    unk110 = 1.0f;
    WStringMap<CategoryData *>::FindResult res = g_audioCategoryTable.Find(L"music");
    if (res.found)
    {
        CategoryData *data = res.it->second;
        unk110 = data->duckVolume;
        unk118 = data->duckPitch;
    }
    SetVolume(unk114);
    SetPitch(unk11C);
    if (unk138 < 1.0f && unk138 > 0.0f)
    {
        int iVar = unk13C;
        if (iVar < 1)
        {
            unk138 = 1.0f;
            return;
        }
        float t = (float)((double)iVar * 0.0010000000474974513);
        float r = param_1 / t + unk138;
        unk138 = r;
        if (r > 1.0f)
        {
            unk138 = 1.0f;
            return;
        }
        return;
    }
}

// From src/Audio/0x005C4060_EclipsePrivate_CMusicThemeContent_FMOD_Restart.cpp
// FUNCTION: 0x005C4060
void EclipsePrivate::CMusicThemeContent_FMOD::Restart()
{
    if (HasProjectFileChanged())
    {
        unkD8 = g_emptyString;
        unkF4 = (unk4C + L'/') + unk68;
        StopAllEvents(0);
        unk128 = 2;
        unk120 = 0;
        unkD8 = unkA0;
        unk15D = 0;
    }
}

// From
// src/Audio/0x005C4680_EclipsePrivate_CMusicThemeContent_FMOD_CMusicThemeContent_FMOD.cpp
// FUNCTION: 0x005C4680
EclipsePrivate::CMusicThemeContent_FMOD::CMusicThemeContent_FMOD() : unk14C(0)
{
    unk124 = 0.0f;
    unk44 = 0;
    unk2C = 0;
    unk110 = 1.0f;
    unk30 = 0;
    unk114 = 1.0f;
    unk48 = 0;
    unk34 = 0;
    unk118 = 0.0f;
    unk38 = 0;
    unk11C = 0.0f;
    unk24 = 0;
    unk28 = 0;
    unk128 = 0;
    unk120 = 0;
    unk138 = 1.0f;
    unk13C = 0;
    unk140 = 0;
    unk144 = 0;
    unk15C = 0;
    unk15D = 0;
    unk3C = 0;
    unk40 = 0;
    unk20 = 0;
    unk148 = 0;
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
                unk14C.push_back(*(void **)&local.value);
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

// FUNCTION: 0x005C4B10
void EclipsePrivate::CMusicThemeContent_FMOD::Update(float dt, bool mode)
{
    static const float s_trackWaitSeconds = 12.0f;

    UpdateVolumeAndPitch(dt);
    FMOD_EVENT_STATE state;
    switch (unk128)
    {
    case 3:
        if (unk38 != 0)
        {
            unk38->getState(&state);
            if (state & FMOD_EVENT_STATE_LOADING)
                return;
        }
        if (unk44 != 0)
        {
            unk44->start();
            LogMusicWarning(L"Music failed to start");
        }
        unk12C = 0.0f;
        unk128 = 4;
        return;

    case 4:
        if (unk44 != 0)
        {
            unk44->getState(&state);
            if (state & FMOD_EVENT_STATE_LOADING)
            {
                unk12C += dt;
                if (unk12C < s_trackWaitSeconds)
                    return;
                unk12C = 0.0f;
            }
            if (!(state & FMOD_EVENT_STATE_CHANNELSACTIVE))
            {
                if (unkD8 != L"")
                {
                    if (unkD8 == unkA0)
                    {
                        unkD8.Assign(L"");
                    }
                    else
                    {
                        unk44->setPaused(false);
                        unk44->stop(true);
                        unk38->setPaused(false);
                        unk38->stop(true);
                        unk44 = unk48;
                        unkA0 = unk84;
                        unk128 = 8;
                        return;
                    }
                }
                unk12C += dt;
                if (unk12C < s_trackWaitSeconds)
                    return;
                unk12C = 0.0f;
                unk38->stop(false);
            }
            unk130 = 0;
            if ((unkA0 == L"main" || unkA0 == L"combat") && (unk84 == L"main" || unk84 == L"combat") &&
                (!mode || unk84 != L"combat"))
            {
                unsigned int pos = 0;
                if (unk48 != 0 && IsMusicEventPlaying(unk48, false))
                {
                    FMOD::ChannelGroup *group;
                    if (unk48->getChannelGroup(&group) == FMOD_OK)
                    {
                        GetChannelGroupPositionMs(group, &pos);
                    }
                }
                unk130 = pos;
                if (pos > 0)
                    unk130 = pos + 400;
                ECBase::ECDynArray<unsigned int> &syncPoints =
                    reinterpret_cast<ECBase::ECDynArray<unsigned int> &>(unk14C);
                syncPoints.FUN_005198D0(false);
                FMOD::ChannelGroup *curGroup;
                FMOD_RESULT res = unk44->getChannelGroup(&curGroup);
                if (unk130 > 0)
                {
                    if (res == FMOD_OK)
                    {
                        CollectSyncPoints(curGroup);
                        unsigned int count = syncPoints.size();
                        for (unsigned int i = 0; i < count; ++i)
                        {
                            if (*(unsigned int *)syncPoints.At(i) > pos + 400)
                            {
                                if (*(unsigned int *)syncPoints.At(i) - pos < 15000)
                                {
                                    unk130 = *(unsigned int *)syncPoints.At(i);
                                }
                                break;
                            }
                        }
                    }
                    if (unk130 > 0)
                    {
                        FMOD::ChannelGroup *g;
                        unk44->getChannelGroup(&g);
                        SetChannelGroupPositionMs(g, unk130);
                    }
                }
            }
        }
        unk12C = 0.0f;
        unk134 = 0;
        unk148 = 0;
        unk128 = 5;
        return;

    case 5:
        if (unk44 != 0)
        {
            unk44->getState(&state);
            if (state & FMOD_EVENT_STATE_LOADING)
            {
                unk12C += dt;
                if (unk12C < s_trackWaitSeconds)
                    return;
                unk12C = 0.0f;
            }
            if (unk48 != 0 && unk130 > 0)
            {
                unsigned int pos = 0;
                FMOD::ChannelGroup *group;
                unk48->getChannelGroup(&group);
                if (GetChannelGroupPositionMs(group, &pos) && unk134 < pos)
                {
                    unk134 = pos;
                    if (pos < unk130 && unk130 - pos < 15000)
                    {
                        unk12C += dt;
                        if (unk12C < s_trackWaitSeconds)
                            return;
                        unk12C = 0.0f;
                    }
                }
            }
            if (unk48 != 0)
            {
                if (IsMusicEventPlaying(unk48, false))
                {
                    if (unk38 != 0)
                    {
                        SetEventReverbInstance(unk38, -1);
                        unk38->setPaused(false);
                        if (mode)
                            unk38->stop(false);
                    }
                }
                else
                {
                    if (unk38 != 0)
                        unk38->stop(false);
                }
            }
            unk138 = 0.0001f;
            UpdateVolumeAndPitch(0.0f);
            SetEventReverbInstance(unk44, -1);
            unk44->setPaused(false);
            FMOD::ChannelGroup *group;
            if (unk44->getChannelGroup(&group) == FMOD_OK)
            {
                GetChannelGroupPositionMs(group, (unsigned int *)&unk148);
            }
        }
        unk12C = 0.0f;
        unk128 = 6;
        return;

    case 6:
        unk138 = 0.0001f;
        UpdateVolumeAndPitch(0.0f);
        if (unk44 != 0)
        {
            FMOD::ChannelGroup *group;
            unsigned int pos = 0;
            if (unk44->getChannelGroup(&group) == FMOD_OK && GetChannelGroupPositionMs(group, &pos) &&
                (unsigned int)unk148 >= pos)
            {
                unk12C += dt;
                if (unk12C < s_trackWaitSeconds)
                    return;
                unk12C = 0.0f;
            }
        }
        if (unk48 != 0)
            unk48->stop(false);
        unk128 = 7;
        return;

    case 7:
        if (unk38 != 0)
        {
            if (IsMusicEventPlaying(unk38, false))
                return;
            unk38->stop(false);
            unk38 = 0;
        }
        unk128 = 8;
        return;

    case 9:
        --unk120;
        if (unk120 > 0)
            return;
        StopAllEvents(false);
        unk128 = 2;
        return;

    case 2:
        if (unk38 != 0 && IsMusicEventPlaying(unk38, false))
            return;
        if (unk44 != 0 && IsMusicEventPlaying(unk44, false))
            return;
        if (unk48 != 0 && IsMusicEventPlaying(unk48, false))
            return;
        if (unk24 != 0)
        {
            unk28 = 0;
            unk48 = 0;
            unk34 = 0;
            unk2C = 0;
            unk30 = 0;
            unk44 = 0;
            unk38 = 0;
            unk24 = 0;
            unk3C = 0;
            unk40 = 0;
        }
        unkBC.Assign(L"");
        unk128 = 1;
        LoadTheme();
        return;

    case 1:
    case 8:
        if (unk15C && unk44 != 0 && !IsMusicEventPlaying(unk44, true))
        {
            if (unkD8.size() == 0)
                unkD8.Assign(L"main");
            unk15C = false;
            unk44->stop(false);
            unk44 = 0;
        }
        if (unkD8.size() != 0 && !unk15C)
        {
            SwitchTrack(&unkD8);
            unkD8.Assign(L"");
            unk15D = false;
        }
        break;
    }
}
