namespace EclipsePrivate {
class CContent {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual bool ReturnFalse(void* arg);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual bool ReturnFalse_24();
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    char pad1[0x4c];
    unsigned char notWanted;
    bool Resume();
};

// FUNCTION: 0x005B6690
bool SoundEventInstance::Resume()
{
    if (content != 0) {
        notWanted = 0;
        return content->ReturnFalse_24();
    }
    return false;
}
