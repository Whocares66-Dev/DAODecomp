class GFxSprite {
public:
    int pad0[0x98 / 4];
    struct {
        virtual void Slot00(); virtual void Slot04(); virtual void Slot08();
        virtual void Slot0C(); virtual void Slot10(); virtual void Slot14();
        virtual void Slot18(); virtual void Slot1C(); virtual void Slot20();
        virtual void Slot24(); virtual void Slot28(); virtual void Slot2C();
        virtual int Slot30(int a);
    } *unk98;
    int FUN_0096CE00(int a);
};

// Forwards to virtual slot 0x30 of the object at offset 0x98.
// FUNCTION: 0x0096CE00
int GFxSprite::FUN_0096CE00(int a)
{
    return unk98->Slot30(a);
}



