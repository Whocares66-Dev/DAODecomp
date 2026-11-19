namespace Gff4 {
class BlockRef {
public:
    float GetFloat(unsigned int fieldId, float* value);
};
}

class Attr {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void SetValue(float v);
};

class MapTravelPoint {
public:
    int pad0[0x58 / 4];   // +0x00 .. +0x54
    Attr x;               // +0x58
    int pad1[(0x68 - 0x58 - 4) / 4];
    Attr y;               // +0x68
    void LoadFromSave(Gff4::BlockRef* reader);
};

// FUNCTION: 0x007C66E0
void MapTravelPoint::LoadFromSave(Gff4::BlockRef* reader)
{
    if (*(int*)reader != 0) {
        int zero = 0;
        x.SetValue(reader->GetFloat(0x419a, (float*)&zero));
        zero = 0;
        y.SetValue(reader->GetFloat(0x419b, (float*)&zero));
    }
}
