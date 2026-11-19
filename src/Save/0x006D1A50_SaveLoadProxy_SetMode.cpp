// Candidate for 0x006D1A50 SaveLoadProxy::SetMode.

class SaveLoadAttrInt {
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
    int Get();
};

class SaveLoadProxy {
public:
    char pad0[0xac];
    SaveLoadAttrInt mode;
    void ChooseHero();
    void RefreshSaves();
    void ClearSaves();
    void SetMode(int value);
};

// FUNCTION: 0x006D1A50
void SaveLoadProxy::SetMode(int value)
{
    int* p = (int*)mode.GetAddress_0xC();
    *p = value;
    mode.unk9();
    if (mode.Get() == 2) {
        ChooseHero();
        RefreshSaves();
    } else if (mode.Get() == 1) {
        ChooseHero();
        RefreshSaves();
    } else if (!mode.Get()) {
        ClearSaves();
    }
}
