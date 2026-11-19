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
    TutorialControl(const TutorialControl& other);
    char pad0[0x74];
    TutorialSubobject sub;
    char pad1[0xa4 - 0x78];
    void* Clone();
};

// FUNCTION: 0x00694180
void* TutorialControl::Clone()
{
    return new TutorialControl(*this);
}
