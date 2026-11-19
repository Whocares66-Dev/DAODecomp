// Candidate for 0x0072E6C0 GUI::GUIStartMenu::Close.

namespace GUI {
class GUISystem {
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
    virtual void SetMenuState(int state);
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GUISystem* guiSystem;
};
}

extern GUI::CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIScene {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void Close();
};

class GUIStartMenu : public GUIScene {
public:
    virtual void Close();
};
}

// FUNCTION: 0x0072E6C0
void GUI::GUIStartMenu::Close()
{
    GUIScene::Close();
    g_clientExoApp->guiSystem->SetMenuState(0x12);
}
