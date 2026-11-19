// Candidate for 0x005B6560 SoundEventInstance::IsPlaying.

namespace EclipsePrivate {
class CContent {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual bool ReturnFalse(void* arg);
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool IsPlaying(int arg);
};

// FUNCTION: 0x005B6560
bool SoundEventInstance::IsPlaying(int arg)
{
    if (content != 0)
        return content->ReturnFalse((void*)arg);
    return false;
}
