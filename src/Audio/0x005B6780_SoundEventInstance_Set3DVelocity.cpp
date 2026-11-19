// Candidate for 0x005B6780 SoundEventInstance::Set3DVelocity.

namespace EclipsePrivate {
class CContent {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void Set3DVelocity(void* velocity);
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void Set3DVelocity(void* velocity);
};

// FUNCTION: 0x005B6780
void SoundEventInstance::Set3DVelocity(void* velocity)
{
    if (content)
        content->Set3DVelocity(velocity);
}
