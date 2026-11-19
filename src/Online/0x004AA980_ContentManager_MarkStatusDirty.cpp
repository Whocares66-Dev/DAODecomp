namespace Stub {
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
}

class ContentManager {
public:
    int pad0[0x78 / 4];
    Stub::Stub field_0x78;
    void MarkStatusDirty();
};

// FUNCTION: 0x004AA980
void ContentManager::MarkStatusDirty()
{
    int* p = (int*)field_0x78.GetAddress_0xC();
    *p = *p + 1;
    field_0x78.unk9();
}
