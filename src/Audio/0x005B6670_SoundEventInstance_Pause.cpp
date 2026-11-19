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
    virtual bool ReturnFalse();
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    char pad1[0xC0 - 0x74];
    unsigned char notWanted;
    bool Pause();
};

// FUNCTION: 0x005B6670
bool SoundEventInstance::Pause()
{
    if (content != 0) {
        notWanted = 1;
        return content->ReturnFalse();
    }
    return false;
}
