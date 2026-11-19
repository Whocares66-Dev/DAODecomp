// Candidate for 0x005B65E0 SoundEventInstance::GetInfo.

namespace EclipsePrivate {
class CContent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual bool ReturnFalse_38(void* a, void* b, void* c);
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool GetInfo(void* a, void* b, void* c);
};

// FUNCTION: 0x005B65E0
bool SoundEventInstance::GetInfo(void* a, void* b, void* c)
{
    if (content == 0)
        return false;
    return content->ReturnFalse_38(a, b, c);
}
