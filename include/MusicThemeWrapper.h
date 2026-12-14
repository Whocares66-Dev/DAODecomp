#pragma once
#include "ECBase/ECString.h"

namespace EclipsePrivate
{
class CMusicThemeContent;
}

// The game's handle on the renderer's music theme content: each call forwards
// to the content when there is one (0x005B6CF0..0x005B6E10). The content is
// created through the renderer in the constructor 0x005B9710.
class MusicThemeWrapper
{
  public:
    MusicThemeWrapper();                                                         // 0x005B9710
    ~MusicThemeWrapper();                                                        // 0x005B6CF0: deletes the content
    void Restart();                                                              // 0x005B6D10
    bool SetTheme(const ECBase::ECString &name, int delay);                      // 0x005B6D20
    bool SetTrack(const ECBase::ECString *track, bool returnToMain, bool force); // 0x005B6D40
    void Update(float dt, bool mode);                                            // 0x005B6D60
    void SetVolume(float volume);                                                // 0x005B6D80
    void Stop(int arg);                                                          // 0x005B6DA0
    bool GetReturnToMainOnEnd();                                                 // 0x005B6DB0
    bool IsPlaying(bool needChannels);                                           // 0x005B6DC0
    bool HasTrackEnded();                                                        // 0x005B6DE0
    bool SetMusicState(float state);                                             // 0x005B6DF0
    bool GetCurrentTrackName(ECBase::ECString *outName);                         // 0x005B6E10

    EclipsePrivate::CMusicThemeContent *content; // +0x00
};
