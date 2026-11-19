// Candidate for 0x007C9C40 GetFullMapScene. Check: python tools/daocheck.py <this file>

class GUISystem {
public:
    virtual ~GUISystem() {}
    virtual void unk04() {}
    virtual void unk08() {}
    virtual void unk0C() {}
    virtual void unk10() {}
    virtual void unk14() {}
    virtual void unk18() {}
    virtual void unk1C() {}
    virtual void unk20() {}
    virtual void unk24() {}
    virtual void unk28() {}
    virtual void unk2C() {}
    virtual void unk30() {}
    virtual void unk34() {}
    virtual void unk38() {}
    virtual void unk3C() {}
    virtual void unk40() {}
    virtual void unk44() {}
    virtual void unk48() {}
    virtual void unk4C() {}
    virtual void unk50() {}
    virtual void unk54() {}
    virtual void unk58() {}
    virtual void unk5C() {}
    virtual void* Scene(int id);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x007C9C40
void* GetFullMapScene(void)
{
    return g_clientExoApp->guiSystem->Scene(0xf);
}
