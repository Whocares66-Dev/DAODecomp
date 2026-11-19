#include <string.h>

namespace FMOD {
struct Event {
    static int __stdcall getInfo(Event* event, int* index, char** name, void* info);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    virtual ~CContent_FMOD();
    virtual void vf04();
    virtual bool EnsureEventLoaded();
    virtual void Play();
    virtual void IsPlaying(bool flag);
    virtual void IsValid();
    virtual void IsReady();
    virtual void FreeEvent();
    virtual bool Pause();
    virtual bool Resume();
    virtual void SetPlaybackPositionMs();
    virtual void GetPlaybackPositionMs();
    virtual void GetPositionMs();
    virtual void GetLengthMs();
    virtual bool GetInfo(float* audibility, int* numInstances, int* instancesActive);
    virtual void vf3C();
    virtual bool Stop(bool immediate);
    bool HasEvent(bool flag);
    int pad0[0x29];
    FMOD::Event* unkA8;
    bool GetPositionMs(unsigned int* outMs);
};
}

// FUNCTION: 0x005C06B0
bool EclipsePrivate::CContent_FMOD::GetPositionMs(unsigned int* outMs)
{
    if (HasEvent(false)) {
        int buf[13];
        memset(buf, 0, 0x34);
        if (FMOD::Event::getInfo(unkA8, 0, 0, buf) == 0) {
            *outMs = buf[1];
            return true;
        }
    }
    return false;
}
