class OnlineFeatures {
public:
    void LogoutByPlayer();
    void CancelLogin();
    void SetPrcRebootFlag(unsigned char connecting);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class GuiSystem {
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
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void Fn14(int id);
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUILogin {
public:
    int pad0[0x308 / 4];
    bool flag308;
    bool flag309;
    bool HandleMessage_DoCancelLoginMessage(void* message);
};
}

// FUNCTION: 0x0061B050
bool GUI::GUILogin::HandleMessage_DoCancelLoginMessage(void* message) {
    if (!flag308) {
        EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
    } else {
        EclipseGame::Get()->GetOnlineFeatures()->CancelLogin();
        flag309 = false;
    }
    if (g_clientExoApp != 0) {
        GuiSystem* gs = g_clientExoApp->guiSystem;
        if (gs != 0) {
            gs->Fn14(0x31);
        }
    }
    OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
    if (*((unsigned char*)f + 0xed) != 0) {
        EclipseGame::Get()->GetOnlineFeatures()->SetPrcRebootFlag(0);
    }
    return true;
}
