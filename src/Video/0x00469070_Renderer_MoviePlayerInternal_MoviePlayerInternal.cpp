#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMoviePlayer.h"  // verified class header (tools/adopt.py)

namespace Multithreading {


}

namespace BinkVideo {
void __cdecl ReleaseDrawResources(void* driver);
}

namespace Graphics {
void* __cdecl GetSubmitDriver();

inline IMoviePlayer::~IMoviePlayer() {}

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
    virtual bool Play(const ECBase::ECString& name, bool loop);
    virtual void Pause(bool pause);
    virtual int SetDirectSound(void* sound);
    virtual void SetSoundEnabled(bool enabled);
    virtual void SetVolume(int volume);
    virtual void Stop();
    virtual void SetHidden(bool suspended);
    virtual bool IsPlaying();
    virtual void SetElapsedTime(float seconds);
    virtual void ClearPreloaded();
    virtual float GetDuration(const ECBase::ECString& name);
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
