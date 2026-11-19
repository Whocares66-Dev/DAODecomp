namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

namespace GUI {
class GUIListHolder {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50();
    virtual void unk54(std::wstring* name);
};

class GUIScene {
public:
    void OnShow();
    int pad0[0x1D];   // 0x00..0x73
};

class GUISkills : public GUIScene {
public:
    void OnShow();
    GUIListHolder unk74;   // 0x74
};
}

class GUISystemSub {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50();
    virtual void unk54(int n);
};

class GUISystem {
public:
    int pad0[0x248 / 4];
    GUISystemSub sub248;   // 0x248
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GUISystem* guiSystem;  // 0x158
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0072FBB0
void GUI::GUISkills::OnShow()
{
    {
        std::wstring name("abilities");
        unk74.unk54(&name);
    }
    GUISystem* gs = g_clientExoApp->guiSystem;
    if (gs != 0) {
        gs->sub248.unk54(3);
    }
    GUIScene::OnShow();
}
