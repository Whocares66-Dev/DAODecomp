class Stub {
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
    virtual void unk21(int value);
};

class StubPtr {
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
    virtual void unk21(void* value);
};

class ContentManager {
public:
    int pad0[0xdc / 4];
    StubPtr field_0xDC;
    int pad1[(0x17c - 0xe0) / 4];
    Stub field_0x17C;
    void SelectPurchaseOffer(void* offerId);
    void RefreshPurchaseOffer();
};

// FUNCTION: 0x004AB430
void ContentManager::SelectPurchaseOffer(void* offerId)
{
    field_0x17C.unk21(0);
    field_0xDC.unk21(offerId);
    RefreshPurchaseOffer();
}
