#include <windows.h>

extern "C" __declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(void* frameBuffers, void* info);

void* operator_new(unsigned int size);
extern "C" void* __cdecl memset(void* dst, int value, unsigned int count);
namespace Graphics {
void* __cdecl GetDirectDriver();
}
namespace BinkVideo {
int __cdecl CreatePlaneTextures(void* device, void* frameBuffers);
}

namespace Multithreading {
class ScopedLock {
public:
    int pad0[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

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

namespace Renderer {
class MoviePlayerInternal : public Graphics::IMoviePlayer {
public:
    int field4;
    int mutexBuf[8];
    int field28;
    int field2C;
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
    void CreateFrameBuffers();
};
}

// FUNCTION: 0x00468300
void Renderer::MoviePlayerInternal::CreateFrameBuffers()
{
    Multithreading::ScopedLock lock((void*)mutexBuf, true);
    if (field28 != 0 && field4 != 0 && field2C == 0) {
        field2C = (int)operator_new(0x98);
        memset((void*)field2C, 0, 0x98);
        BinkGetFrameBuffersInfo((void*)field28, (void*)(field2C + 0x20));
        if (!BinkVideo::CreatePlaneTextures(Graphics::GetDirectDriver(), (void*)field2C)) {
            Stop();
        }
    }
}
