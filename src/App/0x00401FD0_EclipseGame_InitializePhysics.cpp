namespace Eclipse {
class PlatformWin32 {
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
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual bool InitializePhysics();
};
}

class EclipseGame {
public:
    char pad0[0xc8];
    Eclipse::PlatformWin32* platform;
    bool InitializePhysics();
};

// FUNCTION: 0x00401FD0
bool EclipseGame::InitializePhysics()
{
    return platform->InitializePhysics();
}
