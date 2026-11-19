namespace Eclipse {
class PlatformWin32 {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void GetClientRect(void* out);
};
}

class EclipseGame {
public:
    char pad0[0xc8];
    Eclipse::PlatformWin32* platform;
    void* GetClientRect(void* out);
};

// FUNCTION: 0x004027C0
void* EclipseGame::GetClientRect(void* out)
{
    platform->GetClientRect(out);
    return out;
}
