#pragma once

#include "CMusicThemeContent.h"
#include <vector>
#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>

#include "ECBase/ECDynArray.h"

namespace EclipsePrivate
{
class CMusicThemeContent_FMOD : public EclipsePrivate::CMusicThemeContent
{
  public:
    virtual ~CMusicThemeContent_FMOD(); // slot 0, 0x005C3E40
    virtual bool SetTheme(const ECBase::ECString &name,
                          int delay); // override slot 1, matched, 0x005C0E20
    virtual bool SetTrack(ECBase::ECString *name, bool p2,
                          bool p3);                          // override slot 2, matched, 0x005BFDF0
    virtual void Update(float dt, bool mode);                // override slot 3, 0x005C4B10
    virtual void Restart();                                  // override slot 4, matched, 0x005C4060
    virtual void SetPaused(bool paused);                     // override slot 5, matched, 0x005BFF20
    virtual void SetVolume(float volume);                    // override slot 6, matched, 0x005BFFC0
    virtual bool SetMusicState(float value);                 // override slot 7, matched, 0x005C0150
    virtual bool GetReturnToMainOnEnd();                     // override slot 8, matched, 0x005C3A50
    virtual void Stop(int unused);                           // override slot 9, matched, 0x005C1010
    virtual bool IsPlaying(bool needChannels);               // override slot 10, matched, 0x005C01B0
    virtual bool HasTrackEnded();                            // override slot 11, matched, 0x005C0200
    virtual void GetDebugText(ECBase::ECString *out);        // override slot 12, matched, 0x005C13A0
    virtual bool GetCurrentTrackName(ECBase::ECString *out); // override slot 13, matched, 0x005C3A60
    void StopAllEvents(bool param_1);
    void StopMusicEvent(void *event, bool immediate);
    void SetMusicEventVolume(void *event, float volume);
    void SetMusicEventPitch(void *event, float pitch);
    void SetPitch(float pitch);
    void SetMusicStateParameter(FMOD::Event *ev, float value);
    bool IsMusicEventPlaying(void *event, bool needChannels);
    bool HasProjectFileChanged();
    CMusicThemeContent_FMOD();
    void UpdateVolumeAndPitch(float param_1);
    bool CollectSyncPoints(FMOD::ChannelGroup *group);
    bool LoadTheme();                         // 0x005C27A0
    bool SwitchTrack(ECBase::ECString *name); // 0x005C2D00
    ECBase::ECString projectPath;             // +0x4 own, 4 files
    FMOD::EventProject *eventProject;         // +0x20 own, 4 files
    FMOD::EventGroup *themeGroup;             // +0x24 own, 4 files
    FMOD::EventGroup *stingerGroup;           // +0x28 own, 4 files
    FMOD::Event *mainEvent;
    FMOD::Event *combatEvent;
    FMOD::Event *deathEvent;
    FMOD::Event *stingerEvent;
    FMOD::Event *fromMainStinger;
    FMOD::Event *toMainStinger;
    FMOD::Event *currentEvent;       // +0x44 own, 3 files; also: int currentEvent (own, 3 files),
                                     // void* currentEvent (own, 2 files)
    FMOD::Event *previousEvent;      // +0x48 own, 3 files; also: int previousEvent (own, 3 files),
                                     // void* previousEvent (own, 1 files)
    ECBase::ECString fevProjectName; // +0x4C own, 6 files; overlapped by weaker: int unk60 +0x60
    ECBase::ECString themeGroupName; // +0x68 own, 6 files
    ECBase::ECString previousTrack;  // +0x84 own, 4 files
    ECBase::ECString currentTrack;   // +0xA0 own, 6 files; also: ECBase::ECString currentTrack (own, 1 files)
    ECBase::ECString currentTheme;   // +0xBC own, 5 files
    ECBase::ECString pendingTrack;   // +0xD8 own, 6 files; also: ECBase::ECString pendingTrack (own, 2 files)
    ECBase::ECString pendingTheme;   // +0xF4 own, 6 files
    float duckVolume;                // +0x110 own, 4 files
    float musicVolume;               // +0x114 own, 4 files
    float duckPitch;                 // +0x118 own, 4 files
    float musicPitch;                // +0x11C own, 4 files
    int themeDelay;                  // +0x120 own, 8 files
    float musicStateValue;           // +0x124 own, 4 files; also: int musicStateValue (own, 3 files)
    int playState;                   // +0x128 own, 11 files
    union {
        char pad_012C[0xC]; // +0x12C
        struct
        {
            float waitTimer;
            unsigned int syncPositionMs;
            unsigned int previousPositionMs;
        };
    };
    float fadeInProgress;                      // +0x138 own, 4 files
    int fadeInMs;                              // +0x13C own, 3 files
    int combatFadeInMs;                        // +0x140 own, 3 files
    int mainFadeInMs;                          // +0x144 own, 3 files
    int switchPositionMs;                      // +0x148 own, 3 files
    ECBase::ECDynArray<void *> syncPointTimes; // +0x14C: built by ECDynArray<?>::ECDynArray(unsigned) 0x00519A40
                                               // (constructor 0x005C4680)
    bool returnToMainOnEnd;                    // +0x15C own, 3 files; also: bool returnToMainOnEnd (own, 1 files)
    bool pendingReturnToMainOnEnd;             // +0x15D own, 4 files
};
} // namespace EclipsePrivate
