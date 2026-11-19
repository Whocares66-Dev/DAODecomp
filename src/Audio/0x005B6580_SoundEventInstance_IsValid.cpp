// Candidate for 0x005B6580 SoundEventInstance::IsValid.

namespace EclipsePrivate {
class CContent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool ReturnFalse();
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool IsValid();
};

// FUNCTION: 0x005B6580
bool SoundEventInstance::IsValid()
{
    if (content != 0)
        return content->ReturnFalse();
    return false;
}
