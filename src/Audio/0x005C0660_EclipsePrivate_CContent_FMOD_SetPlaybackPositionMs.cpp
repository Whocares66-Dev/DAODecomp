namespace FMOD {
struct ChannelGroup;
struct Event {
    static int __stdcall getChannelGroup(Event* event, ChannelGroup** group);
};
}

bool SetChannelGroupPositionMs(FMOD::ChannelGroup* group, unsigned int ms);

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
    bool SetPlaybackPositionMs(unsigned long long ms);
};
}

// FUNCTION: 0x005C0660
bool EclipsePrivate::CContent_FMOD::SetPlaybackPositionMs(unsigned long long ms)
{
    if (HasEvent(false)) {
        FMOD::ChannelGroup* group;
        if (FMOD::Event::getChannelGroup(unkA8, &group) == 0 && group != 0) {
            return SetChannelGroupPositionMs(group, (unsigned int)ms);
        }
    }
    return false;
}
