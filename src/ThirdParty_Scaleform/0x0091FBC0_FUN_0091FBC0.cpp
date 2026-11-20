class GFxCharacter {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void slot24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    int pad04[8];
    GFxCharacter* unk24;
    void FUN_0091FBC0();
};

// Delegates to the object at offset 0x24 through its virtual slot at 0x48.
// FUNCTION: 0x0091FBC0
void GFxCharacter::FUN_0091FBC0() {
    unk24->unk48();
}

