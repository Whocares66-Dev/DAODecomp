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
typedef char StdOffset0_unk04[offsetof(StdLayoutClass0, projectPath) == 0x4 ? 1 : -1];
typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, eventProject) == 0x20 ? 1 : -1];
typedef char StdOffset0_unk24[offsetof(StdLayoutClass0, themeGroup) == 0x24 ? 1 : -1];
typedef char StdOffset0_unk28[offsetof(StdLayoutClass0, stingerGroup) == 0x28 ? 1 : -1];
typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, mainEvent) == 0x2C ? 1 : -1];
typedef char StdOffset0_unk30[offsetof(StdLayoutClass0, combatEvent) == 0x30 ? 1 : -1];
typedef char StdOffset0_unk34[offsetof(StdLayoutClass0, deathEvent) == 0x34 ? 1 : -1];
typedef char StdOffset0_unk38[offsetof(StdLayoutClass0, stingerEvent) == 0x38 ? 1 : -1];
typedef char StdOffset0_unk3C[offsetof(StdLayoutClass0, fromMainStinger) == 0x3C ? 1 : -1];
typedef char StdOffset0_unk40[offsetof(StdLayoutClass0, toMainStinger) == 0x40 ? 1 : -1];
typedef char StdOffset0_unk44[offsetof(StdLayoutClass0, currentEvent) == 0x44 ? 1 : -1];
typedef char StdOffset0_unk48[offsetof(StdLayoutClass0, previousEvent) == 0x48 ? 1 : -1];
typedef char StdOffset0_unk4C[offsetof(StdLayoutClass0, fevProjectName) == 0x4C ? 1 : -1];
typedef char StdOffset0_unk68[offsetof(StdLayoutClass0, themeGroupName) == 0x68 ? 1 : -1];
typedef char StdOffset0_unk84[offsetof(StdLayoutClass0, previousTrack) == 0x84 ? 1 : -1];
typedef char StdOffset0_unkA0[offsetof(StdLayoutClass0, currentTrack) == 0xA0 ? 1 : -1];
typedef char StdOffset0_unkBC[offsetof(StdLayoutClass0, currentTheme) == 0xBC ? 1 : -1];
typedef char StdOffset0_unkD8[offsetof(StdLayoutClass0, pendingTrack) == 0xD8 ? 1 : -1];
typedef char StdOffset0_unkF4[offsetof(StdLayoutClass0, pendingTheme) == 0xF4 ? 1 : -1];
typedef char StdOffset0_unk110[offsetof(StdLayoutClass0, duckVolume) == 0x110 ? 1 : -1];
typedef char StdOffset0_unk114[offsetof(StdLayoutClass0, musicVolume) == 0x114 ? 1 : -1];
typedef char StdOffset0_unk118[offsetof(StdLayoutClass0, duckPitch) == 0x118 ? 1 : -1];
typedef char StdOffset0_unk11C[offsetof(StdLayoutClass0, musicPitch) == 0x11C ? 1 : -1];
typedef char StdOffset0_unk120[offsetof(StdLayoutClass0, themeDelay) == 0x120 ? 1 : -1];
typedef char StdOffset0_unk124[offsetof(StdLayoutClass0, musicStateValue) == 0x124 ? 1 : -1];
typedef char StdOffset0_unk128[offsetof(StdLayoutClass0, playState) == 0x128 ? 1 : -1];
typedef char StdOffset0_pad_012C[offsetof(StdLayoutClass0, pad_012C) == 0x12C ? 1 : -1];
typedef char StdOffset0_unk138[offsetof(StdLayoutClass0, fadeInProgress) == 0x138 ? 1 : -1];
typedef char StdOffset0_unk13C[offsetof(StdLayoutClass0, fadeInMs) == 0x13C ? 1 : -1];
typedef char StdOffset0_unk140[offsetof(StdLayoutClass0, combatFadeInMs) == 0x140 ? 1 : -1];
typedef char StdOffset0_unk144[offsetof(StdLayoutClass0, mainFadeInMs) == 0x144 ? 1 : -1];
typedef char StdOffset0_unk148[offsetof(StdLayoutClass0, switchPositionMs) == 0x148 ? 1 : -1];
typedef char StdOffset0_unk14C[offsetof(StdLayoutClass0, syncPointTimes) == 0x14C ? 1 : -1];
typedef char StdOffset0_unk15C[offsetof(StdLayoutClass0, returnToMainOnEnd) == 0x15C ? 1 : -1];
typedef char StdOffset0_unk15D[offsetof(StdLayoutClass0, pendingReturnToMainOnEnd) == 0x15D ? 1 : -1];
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
    if (pendingTrack == DAT_00adef14 && currentTrack == *name && playState == 8)
        return true;
    if (p3 || *name == DAT_00afed2c)
        returnToMainOnEnd = 0;
    pendingTrack = *name;
    pendingReturnToMainOnEnd = p2;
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
    pendingTrack.Assign(DAT_00adef14);
    themeDelay = 0;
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
    if (stingerEvent != 0 && IsMusicEventPlaying((void *)stingerEvent, false))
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
bool EclipsePrivate::CMusicThemeContent_FMOD::GetReturnToMainOnEnd()
{
    return returnToMainOnEnd;
}

// From
// src/Audio/0x005C3A60_EclipsePrivate_CMusicThemeContent_FMOD_GetCurrentTrackName.cpp
// FUNCTION: 0x005C3A60
bool EclipsePrivate::CMusicThemeContent_FMOD::GetCurrentTrackName(ECBase::ECString *out)
{
    *out = currentTrack;
    return true;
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
                syncPointTimes.push_back(*(void **)&local.value);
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
                ECBase::ECDynArray<unsigned int> &syncPoints =
                    reinterpret_cast<ECBase::ECDynArray<unsigned int> &>(syncPointTimes);
                syncPoints.FUN_005198D0(false);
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
                            if (*(unsigned int *)syncPoints.At(i) > pos + 400)
                            {
                                if (*(unsigned int *)syncPoints.At(i) - pos < 15000)
                                {
                                    syncPositionMs = *(unsigned int *)syncPoints.At(i);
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
