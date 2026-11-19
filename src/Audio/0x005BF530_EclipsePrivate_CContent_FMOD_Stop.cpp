namespace FMOD {
struct Event {
    static int __stdcall stop(Event* event, bool immediate);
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
    int pad0[0x29];
    FMOD::Event* unkA8;
};
}

// FUNCTION: 0x005BF530
bool EclipsePrivate::CContent_FMOD::Stop(bool immediate)
{
    if (unkA8 == 0) {
        return false;
    }
    if (immediate) {
        IsPlaying(true);
    }
    if (FMOD::Event::stop(unkA8, immediate) == 0) {
        return true;
    }
    return false;
}
