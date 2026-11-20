class GFxCharacter {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    int pad04[8];
    GFxCharacter* unk24;
    void FUN_0091FBF0();
};

// Forwards to the object at offset 0x24's virtual slot 0x54.
// FUNCTION: 0x0091FBF0
void GFxCharacter::FUN_0091FBF0() {
    unk24->Slot54();
}
