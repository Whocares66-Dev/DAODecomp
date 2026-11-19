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
    virtual void unk21(int a);
    int pad[3];
};

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void push_back(const T& v);
};
}

class OnlineFeatures {
public:
    void LogoutByPlayer();
    char pad0[0x11c];
    std::vector<unsigned int> list11c;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class DragonAgeGUISystem {
public:
    void HideAndUnstack(int sceneId);
};

class GUILogin {
public:
    char pad0[0x258];
    ActiveWidget widget258;
    ActiveWidget widget268;
    char pad1[0x308 - 0x278];
    bool flag308;
    bool HandleMessage_CancelTOSMessage(void* message);
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0061D6B0
bool GUI::GUILogin::HandleMessage_CancelTOSMessage(void* message) {
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0) {
        widget258.unk21(0);
        widget268.unk21(0);
        gui->HideAndUnstack(0x35);
        if (!flag308) {
            EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
            unsigned int v = 0x27;
            EclipseGame* g = EclipseGame::Get();
            OnlineFeatures* f = g->GetOnlineFeatures();
            f->list11c.push_back(v);
        }
        return true;
    }
    return false;
}
