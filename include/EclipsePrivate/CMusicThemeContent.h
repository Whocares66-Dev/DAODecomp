#pragma once
#include "ECBase/ECString.h"

namespace EclipsePrivate
{
class CMusicThemeContent
{
  public:
    virtual ~CMusicThemeContent()
    {
    } // slot 0, 0x005BE1A0
    virtual bool SetTheme(const ECBase::ECString &name,
                          int delay); /* new slot 1, not yet matched, named after
                                         EclipsePrivate::CMusicThemeContent_FMOD::SetTheme */
    virtual bool SetTrack(const ECBase::ECString *name, bool returnToMain,
                          bool force);                /* new slot 2, not yet matched, named after
                                                      EclipsePrivate::CMusicThemeContent_FMOD::SetTrack */
    virtual void Update(float dt, bool mode);         /* new slot 3, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::Update */
    virtual void Restart();                           /* new slot 4, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::Restart */
    virtual void SetPaused(bool paused);              /* new slot 5, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::SetPaused */
    virtual void SetVolume(float volume);             /* new slot 6, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::SetVolume */
    virtual bool SetMusicState(float value);          /* new slot 7, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::SetMusicState */
    virtual bool GetReturnToMainOnEnd();              /* new slot 8, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::GetReturnToMainOnEnd
                                                       */
    virtual void Stop(int unused);                    /* new slot 9, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::Stop */
    virtual bool IsPlaying(bool needChannels);        /* new slot 10, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::IsPlaying
                                                       */
    virtual bool HasTrackEnded();                     /* new slot 11, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::HasTrackEnded */
    virtual void GetDebugText(ECBase::ECString *out); /* new slot 12, not yet matched, named after
                                                         EclipsePrivate::CMusicThemeContent_FMOD::GetDebugText */
    virtual bool GetCurrentTrackName(
        ECBase::ECString *out); /* new slot 13, not yet matched, named after
                                   EclipsePrivate::CMusicThemeContent_FMOD::GetCurrentTrackName
                                 */
};
} // namespace EclipsePrivate
