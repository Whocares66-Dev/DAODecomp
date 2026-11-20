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
    virtual unsigned int vf40();
    char pad04[0x20];
    GFxCharacter* unk24;
    unsigned int FUN_0091FBA0();
};

// Returns the result of virtual slot 0x40 on the object at offset 0x24, or zero.
// FUNCTION: 0x0091FBA0
unsigned int GFxCharacter::FUN_0091FBA0()
{
    if (unk24 != 0)
        return unk24->vf40();
    return 0;
}
