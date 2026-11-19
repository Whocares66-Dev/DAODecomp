namespace EclipsePrivate {
class CContent {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual unsigned char SetPlaybackPositionMs(unsigned long long ms);
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    unsigned char SetPlaybackPositionMs(unsigned long long ms);
};

// FUNCTION: 0x005B6600
unsigned char SoundEventInstance::SetPlaybackPositionMs(unsigned long long ms)
{
    if (content == 0)
        return 0;
    return content->SetPlaybackPositionMs(ms);
}
