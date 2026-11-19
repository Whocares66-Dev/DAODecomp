#include <windows.h>

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[8];
};

class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    int pad[2];
};
}

class StringMap {
public:
    StringMap(int pred);
    ~StringMap();
    int pad[8];
};

class IRendererStub {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void* Slot6(void* out);
};

namespace Graphics {
void* GetDirectDriver();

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

namespace BinkVideo {
void CreateDrawResources(void* device, unsigned int width, unsigned int height);
}

namespace Renderer {
class MoviePlayerInternal : public Graphics::IMoviePlayer {
public:
    MoviePlayerInternal(void* renderer);
    int field4;
    Multithreading::Mutex mutex;
    int field28;
    int field2C;
    float field30;
    float field34;
    float field38;
    float field3C;
    float field40;
    bool flag44;
    bool flag45;
    bool flag46;
    bool flag47;
    float field48;
    int field4C;
    int field50;
    bool flag54;
    StringMap obj58;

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

// FUNCTION: 0x00468D00
Renderer::MoviePlayerInternal::MoviePlayerInternal(void* renderer)
    : field4((int)renderer), mutex(true, 0), field28(0), field2C(0),
      field30(1.0f), field34(1.0f), field38(0.0f), field3C(0.0f), field40(1.0f),
      flag44(false), flag45(false), flag46(false), flag47(false),
      field48(0.0f), field50(0x8000), flag54(true), obj58(0)
{
    int buf1[3];
    int buf2[3];
    Multithreading::ScopedLock lock(&mutex, true);
    IRendererStub* r = (IRendererStub*)field4;
    unsigned int* pw = (unsigned int*)r->Slot6(buf1);
    unsigned int* p2 = (unsigned int*)r->Slot6(buf2);
    BinkVideo::CreateDrawResources(Graphics::GetDirectDriver(), *pw, p2[1]);
}
