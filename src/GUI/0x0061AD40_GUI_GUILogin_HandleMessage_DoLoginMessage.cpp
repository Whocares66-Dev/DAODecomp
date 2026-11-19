#include <windows.h>

namespace std {
class wstring {
public:
    int pad[3];
    wchar_t buf[8];
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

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
    virtual void vf34(int id);
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class TextSink {
public:
    int pad[1];
    void* GetAddress_0xC();
};

class SubObj {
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
    virtual void vf54(std::wstring& s);
};

class OnlineFeatures {
public:
    int pad0[0xa4 / 4];
    SubObj sub_a4;
    int pad1[(0x6b94 - 0xa8) / 4];
    std::wstring str6b94;
    std::wstring str6bb0;
    void Login();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUILogin {
public:
    int pad0[0x110 / 4];
    TextSink sink110;
    int pad1[(0x138 - 0x114) / 4];
    TextSink sink138;
    bool HandleMessage_DoLoginMessage(void* message);
};
}

// FUNCTION: 0x0061AD40
bool GUI::GUILogin::HandleMessage_DoLoginMessage(void* message) {
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0) {
        char tag[16];
        g_clientExoApp->guiSystem->vf34(0x31);
        tag[0] = 0;
        EclipseGame* game = EclipseGame::Get();
        OnlineFeatures* features = game->GetOnlineFeatures();
        std::wstring tmp(*(const std::wstring*)sink110.GetAddress_0xC());
        features->str6b94 = tmp;
        features->sub_a4.vf54(features->str6b94);
        tmp = *(const std::wstring*)sink138.GetAddress_0xC();
        features->str6bb0 = tmp;
        features->Login();
    }
    return true;
}
