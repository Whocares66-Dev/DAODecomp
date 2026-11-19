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
    void* GetAddress_0xC();
};

class ContentManager {
public:
    int pad0[0x58 / 4];
    Stub offerSource;
    void MarkOffersDirty();
};

// FUNCTION: 0x004AA940
void ContentManager::MarkOffersDirty()
{
    int* p = (int*)offerSource.GetAddress_0xC();
    *p = *p + 1;
    offerSource.unk9();
}
