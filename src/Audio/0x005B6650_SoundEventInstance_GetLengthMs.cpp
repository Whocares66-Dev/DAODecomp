// Candidate for 0x005B6650 SoundEventInstance::GetLengthMs.

namespace EclipsePrivate {
class CContent {
public:
    virtual void unkSlot0();
    virtual void unkSlot1();
    virtual void unkSlot2();
    virtual void unkSlot3();
    virtual void unkSlot4();
    virtual void unkSlot5();
    virtual void unkSlot6();
    virtual void unkSlot7();
    virtual void unkSlot8();
    virtual void unkSlot9();
    virtual void unkSlot10();
    virtual void unkSlot11();
    virtual void unkSlot12();
    virtual bool GetLengthMs(void* a, void* b);
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool GetLengthMs(void* a, void* b);
};

// FUNCTION: 0x005B6650
bool SoundEventInstance::GetLengthMs(void* a, void* b)
{
    if (content == 0)
        return false;
    return content->GetLengthMs(a, b);
}
