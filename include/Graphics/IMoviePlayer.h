#pragma once

namespace ECBase
{
class ECString;
}

namespace Graphics
{
class IMoviePlayer
{
  public:
    virtual bool Preload(ECBase::ECString *name) = 0;
    virtual bool Play(const ECBase::ECString &name,
                      bool loop) = 0; // the name goes to
                                      // ECFileAccess::Aliases::Path (0x00469390)
    virtual void Pause(bool pause) = 0;
    virtual int SetDirectSound(void *sound) = 0;
    virtual void SetSoundEnabled(bool enabled) = 0;
    virtual void SetVolume(int volume) = 0;
    virtual void Stop() = 0;
    virtual void SetHidden(bool suspended) = 0;
    virtual bool IsPlaying() = 0;
    virtual void SetElapsedTime(float seconds) = 0;
    virtual void ClearPreloaded() = 0;
    virtual float GetDuration(const ECBase::ECString &name) = 0; // the name goes to ECFileAccess::Aliases::Path
                                                                 // (0x00468BF0)
    virtual void SetCropToFill(bool cover) = 0;
    virtual void OnDeviceReset() = 0;
    virtual ~IMoviePlayer();
};
} // namespace Graphics
