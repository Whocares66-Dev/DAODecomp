class Stub {
public:
    unsigned char GetByte_0xC();
};

class TutorialSubobject {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void SetEnabled(unsigned char enabled);
};

class TutorialControl {
public:
    char pad0[0x74];
    TutorialSubobject sub;
    void SetEnabled(unsigned char enabled);
};

// FUNCTION: 0x00692E60
void TutorialControl::SetEnabled(unsigned char enabled)
{
    TutorialSubobject* s = &sub;
    unsigned char cur = ((Stub*)s)->GetByte_0xC();
    if (enabled != cur) {
        s->SetEnabled(enabled);
    }
}
