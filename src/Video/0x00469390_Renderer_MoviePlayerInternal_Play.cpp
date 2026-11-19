#include <windows.h>

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    int pad[2];
};
}

namespace std {
struct wstring {
    wchar_t* ptr;
    unsigned int size;
    unsigned int res;
    wchar_t buf[8];
    ~wstring();
};
}

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    std::wstring Path(void* name);
};
}

namespace Renderer {
class MoviePlayerInternal {
public:
    int field4;
    int mutexBuf[8];
    char pad1[0x45 - 0x28];
    bool flag45;
    bool flag46;
    char pad2[0x48 - 0x47];
    float field48;
    char pad3[0x58 - 0x4C];
    int obj58[8];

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
    virtual void ApplyVolume();

    void OpenMovie(void* path, bool loop);
    void CreateFrameBuffers();
};
}

// FUNCTION: 0x00469390
bool Renderer::MoviePlayerInternal::Play(void* name, bool loop)
{
    Multithreading::ScopedLock lock(mutexBuf, true);
    Stop();
    field48 = 0.0f;
    std::wstring path = ECFileAccess::Aliases::Get()->Path(name);
    if (field4 != 0) {
        OpenMovie(&path, loop);
        CreateFrameBuffers();
        flag45 = true;
    }
    ApplyVolume();
    return true;
}
