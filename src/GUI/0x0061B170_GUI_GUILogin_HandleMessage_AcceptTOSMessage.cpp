namespace GUI {
class DragonAgeGUISystem {
public:
    void HideAndUnstack(int sceneId);
};
}

class OnlineFeatures {
public:
    void AcceptTermsOfService(bool termsAccepted);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ActiveWidget {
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
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void SetActive(bool active);
};

namespace GUI {
class GUILogin {
public:
    int pad0[0x258 / 4];
    ActiveWidget widget258;
    int pad1[(0x268 - 0x25c) / 4];
    ActiveWidget widget268;
    int pad2[(0x308 - 0x26c) / 4];
    bool flag308;
    bool HandleMessage_AcceptTOSMessage(void* message);
};
}

// FUNCTION: 0x0061B170
bool GUI::GUILogin::HandleMessage_AcceptTOSMessage(void* message) {
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0) {
        widget258.SetActive(true);
        widget268.SetActive(true);
        gui->HideAndUnstack(0x35);
        if (!flag308) {
            EclipseGame::Get()->GetOnlineFeatures()->AcceptTermsOfService(true);
        }
        return true;
    }
    return false;
}
