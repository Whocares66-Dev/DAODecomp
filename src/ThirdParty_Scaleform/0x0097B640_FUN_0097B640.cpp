class GFxASCharacter {
public:    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual GFxASCharacter* vf21();    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual bool FUN_0097B640();
    int pad04[34];
    unsigned short unk8C;
};

// Resolves the character's state locally or through its associated character.
// FUNCTION: 0x0097B640
bool GFxASCharacter::FUN_0097B640()
{
    unsigned short flags = unk8C & 0x180;
    if (unk8C & 0x180)
        return flags == 0x180;
    GFxASCharacter* character = vf21();
    if (character != this)
        return character->FUN_0097B640();
    return true;
}


