namespace Stub {
class Base {
public:
    void* GetAddress_0xC();
};
}

class Attr {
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

class SaveLoadProxy {
public:
    char pad0[0x170];
    Attr flag170;
    void SetFlag_0x170(bool value);
};

// FUNCTION: 0x006CBA90
void SaveLoadProxy::SetFlag_0x170(bool value)
{
    void* p = flag170.GetAddress_0xC();
    *(bool*)p = value;
    flag170.unk9();
}
