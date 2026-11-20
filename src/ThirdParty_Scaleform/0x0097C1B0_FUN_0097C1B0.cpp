class GFxCharacter {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual GFxCharacter* vf40();
    void FUN_00933EA0();
    void FUN_0097C1B0();
};

// Forwards the virtual slot 0x40 result to FUN_00933EA0.
// FUNCTION: 0x0097C1B0
void GFxCharacter::FUN_0097C1B0()
{
    vf40()->FUN_00933EA0();
}
