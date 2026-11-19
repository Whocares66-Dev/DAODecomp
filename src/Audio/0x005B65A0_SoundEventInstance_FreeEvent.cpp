// Candidate for 0x005B65A0 SoundEventInstance::FreeEvent.

namespace EclipsePrivate {
class CContent {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual bool ReturnFalse_1C();
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    unsigned char FreeEvent();
};

// FUNCTION: 0x005B65A0
unsigned char SoundEventInstance::FreeEvent()
{
    if (content)
        return content->ReturnFalse_1C();
    return 0;
}
