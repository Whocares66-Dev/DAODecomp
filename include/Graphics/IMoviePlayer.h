#pragma once

namespace Graphics {
class IMoviePlayer {
public:
    virtual bool Preload(void* name) = 0;
    virtual bool Play(void* name, bool loop) = 0;
    virtual void Pause(bool pause) = 0;
    virtual void SetDirectSound(void* sound) = 0;
    virtual void SetSoundEnabled(bool enabled) = 0;
    virtual void SetVolume(int volume) = 0;
    virtual void Stop() = 0;
    virtual void SetHidden(bool suspended) = 0;
    virtual bool IsPlaying() = 0;
    virtual void SetElapsedTime(float seconds) = 0;
    virtual void ClearPreloaded() = 0;
    virtual float GetDuration(void* name) = 0;
    virtual void SetCropToFill(bool cover) = 0;
    virtual void OnDeviceReset() = 0;
    virtual ~IMoviePlayer();
};
}
