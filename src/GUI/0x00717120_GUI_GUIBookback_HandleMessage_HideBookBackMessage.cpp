namespace GUI {
class GUIBookback {
public:
    bool HandleMessage_HideBookBackMessage(void* message);
};
}

class GuiSystem {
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
    virtual void SetCursorMode(int mode);
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual bool IsActive();
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00717120
bool GUI::GUIBookback::HandleMessage_HideBookBackMessage(void* message)
{
    if (!g_clientExoApp->guiSystem->IsActive()) {
        g_clientExoApp->guiSystem->SetCursorMode(0x3b);
    }
    return true;
}
