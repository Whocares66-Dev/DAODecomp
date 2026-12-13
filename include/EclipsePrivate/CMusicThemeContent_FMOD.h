#pragma once

#include "CMusicThemeContent.h"
#include <vector>
#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>

#include "ECBase/ECDynArray.h"
namespace FMOD
{
class Event;
}

namespace EclipsePrivate
{
class CMusicThemeContent_FMOD : public EclipsePrivate::CMusicThemeContent
{
  public:
    virtual ~CMusicThemeContent_FMOD(); // slot 0, 0x005C3E40
    virtual bool SetTheme(const ECBase::ECString &name,
                          int delay); // override slot 1, matched, 0x005C0E20
    virtual bool SetTrack(const ECBase::ECString *name, bool returnToMain,
                          bool force);                       // override slot 2, matched, 0x005BFDF0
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
    void StopAllEvents(bool immediate);
    void StopMusicEvent(FMOD::Event *event, bool immediate);
    void SetMusicEventVolume(FMOD::Event *event, float volume);
    void SetMusicEventPitch(FMOD::Event *event, float pitch);
    void SetPitch(float pitch);
    void SetMusicStateParameter(FMOD::Event *ev, float value);
    bool IsMusicEventPlaying(FMOD::Event *event, bool needChannels);
    bool HasProjectFileChanged();
    CMusicThemeContent_FMOD();
    void UpdateVolumeAndPitch(float dt);
    bool CollectSyncPoints(FMOD::ChannelGroup *group);
    bool LoadTheme();                         // 0x005C27A0
    bool SwitchTrack(ECBase::ECString *name); // 0x005C2D00
    ECBase::ECString projectPath;             // +0x4
    FMOD::EventProject *eventProject;         // +0x20
    FMOD::EventGroup *themeGroup;             // +0x24
    FMOD::EventGroup *stingerGroup;           // +0x28
    FMOD::Event *mainEvent;
    FMOD::Event *combatEvent;
    FMOD::Event *deathEvent;
    FMOD::Event *stingerEvent;
    FMOD::Event *fromMainStinger;
    FMOD::Event *toMainStinger;
    FMOD::Event *currentEvent;                       // +0x44
    FMOD::Event *previousEvent;                      // +0x48
    ECBase::ECString fevProjectName;                 // +0x4C
    ECBase::ECString themeGroupName;                 // +0x68
    ECBase::ECString previousTrack;                  // +0x84
    ECBase::ECString currentTrack;                   // +0xA0
    ECBase::ECString currentTheme;                   // +0xBC
    ECBase::ECString pendingTrack;                   // +0xD8
    ECBase::ECString pendingTheme;                   // +0xF4
    float duckVolume;                                // +0x110
    float musicVolume;                               // +0x114
    float duckPitch;                                 // +0x118
    float musicPitch;                                // +0x11C
    int themeDelay;                                  // +0x120
    float musicStateValue;                           // +0x124
    int playState;                                   // +0x128
    float waitTimer;                                 // +0x12C
    unsigned int syncPositionMs;                     // +0x130
    unsigned int previousPositionMs;                 // +0x134
    float fadeInProgress;                            // +0x138
    int fadeInMs;                                    // +0x13C
    int combatFadeInMs;                              // +0x140
    int mainFadeInMs;                                // +0x144
    unsigned int switchPositionMs;                   // +0x148
    ECBase::ECDynArray<unsigned int> syncPointTimes; // +0x14C: built by ECDynArray<unsigned int>::ECDynArray(unsigned)
                                                     // (constructor 0x005C4680)
    bool returnToMainOnEnd;                          // +0x15C
    bool pendingReturnToMainOnEnd;                   // +0x15D
};
} // namespace EclipsePrivate
