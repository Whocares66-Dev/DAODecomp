namespace std {
class wstring {
public:
    int pad[5];
    ~wstring();
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    LocString* AssignText(const wchar_t* text);
    void* SetStringId(unsigned int stringId);
    void* GetText();
    int pad0[2];
    std::wstring text;
    int pad[3];
};

namespace ECBase {
class ECString {
public:
    int buf[7];
    void Assign(const wchar_t* s);
};
}

class PopupData {
public:
    PopupData();
    ~PopupData();
    LocString text;
    LocString b;
    int padB[(0xc8 - 0x28 - 0x28) / 4];
    ECBase::ECString ecCC;
    int padC[(0x138 - 0xc8 - 0x1c) / 4];
    bool flag13c;
    char padD[0x1b + 0xc + 4];
};

class OnlineFeatures {
public:
    unsigned char pad0[0xe6];
    unsigned char acceptedE6;
    void AcceptTermsOfService(bool termsAccepted);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class DragonAgeGUISystem {
public:
    void ShowPopup(PopupData* popup);
};
}

class ClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};
extern ClientExoApp* g_clientExoApp;

class ActiveWidget {
public:
    bool GetByte_0xC();
};

namespace GUI {
class GUILogin {
public:
    bool StoreAccountCreationDetails();
    bool HandleMessage_DoCreateAccountMessage(void* message);
    char pad0[0x258];
    ActiveWidget widget258;
    char pad1[0x268 - 0x259];
    ActiveWidget widget268;
    char pad2[0x309 - 0x269];
    bool flag309;
};
}

// FUNCTION: 0x0061BF10
bool GUI::GUILogin::HandleMessage_DoCreateAccountMessage(void* message) {
    if (widget258.GetByte_0xC() && widget268.GetByte_0xC()) {
        OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->acceptedE6 != 0) {
            if (!flag309) {
                EclipseGame::Get()->GetOnlineFeatures()->AcceptTermsOfService(widget258.GetByte_0xC());
                flag309 = true;
            } else {
                return StoreAccountCreationDetails();
            }
        }
        return true;
    }
    GUI::DragonAgeGUISystem* sys = g_clientExoApp->guiSystem;
    if (sys != 0) {
        PopupData popup;
        popup.text.AssignText((const wchar_t*)LocString(0x5b68a).GetText());
        popup.flag13c = false;
        popup.b.SetStringId(0x4f76b);
        popup.ecCC.Assign(L"GUILogin.ErrorResult");
        sys->ShowPopup(&popup);
    }
    return false;
}
