namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> class vector {
public:
    int pad[4];
    void push_back(const T& v);
};
}

class DragonAgeGUISystem {
public:
    void HideAndUnstack(int sceneId);
};

class OnlineFeatures {
public:
    char pad0[0x11c];
    std::vector<unsigned int> list11c;
    void LogoutByPlayer();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class CClientExoApp {
public:
    char pad0[0x158];
    DragonAgeGUISystem* guiSystem;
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
    virtual void unk21(int a);
};

class TextSink {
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
    virtual void SetText(const std::wstring& s);
};

namespace GUI {
class GUILogin {
public:
    int pad0[0x110 / 4];
    TextSink sink110;
    int pad1[(0x138 - 0x114) / 4];
    TextSink sink138;
    int pad2[(0x258 - 0x13c) / 4];
    ActiveWidget widget258;
    int pad3[(0x268 - 0x25c) / 4];
    ActiveWidget widget268;
    int pad4[(0x308 - 0x26c) / 4];
    bool flag308;
    bool flag309;
    bool HandleMessage_CancelAccountCreationMessage(void* message);
};
}

// FUNCTION: 0x0061D540
bool GUI::GUILogin::HandleMessage_CancelAccountCreationMessage(void* message) {
    DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    unsigned int v;
    if (EclipseGame::Get() != 0 && gui != 0) {
        gui->HideAndUnstack(0x33);
        EclipseGame::Get()->GetOnlineFeatures()->LogoutByPlayer();
        v = 0x27;
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        f->list11c.push_back(v);
        flag308 = false;
        flag309 = false;
        widget258.unk21(0);
        widget268.unk21(0);
    }
    std::wstring s(L"");
    sink138.SetText(s);
    return true;
}
