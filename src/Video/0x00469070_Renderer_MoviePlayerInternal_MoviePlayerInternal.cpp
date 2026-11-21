#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};

}

namespace BinkVideo {
void __cdecl ReleaseDrawResources(void* driver);
}

namespace Graphics {
void* __cdecl GetSubmitDriver();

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
    virtual ~IMoviePlayer() {}
};
}

namespace Renderer {
class UnkObj58 {
public:
    int pad;
    ~UnkObj58();
};

class MoviePlayerInternal : public Graphics::IMoviePlayer {
public:
    int field4;
    Multithreading::Mutex mutex;
    char pad1[0x58 - 0x28];
    UnkObj58 obj58;
    virtual void ApplyVolume();
    virtual bool Preload(void* name);
    virtual bool Play(void* name, bool loop);
    virtual void Pause(bool pause);
    virtual void SetDirectSound(void* sound);
    virtual void SetSoundEnabled(bool enabled);
    virtual void SetVolume(int volume);
    virtual void Stop();
    virtual void SetHidden(bool suspended);
    virtual bool IsPlaying();
    virtual void SetElapsedTime(float seconds);
    virtual void ClearPreloaded();
    virtual float GetDuration(void* name);
    virtual void SetCropToFill(bool cover);
    virtual void OnDeviceReset();
    virtual ~MoviePlayerInternal();
};
}

// FUNCTION: 0x00469070
Renderer::MoviePlayerInternal::~MoviePlayerInternal()
{
    Multithreading::ScopedLock lock(&mutex, true);
    Stop();
    ClearPreloaded();
    BinkVideo::ReleaseDrawResources(Graphics::GetSubmitDriver());
    field4 = 0;
}
