#include "ECBase/ECString.h"
#define STDWSTRING_H
#define LOCSTRING_GETTEXT_VOID
#include "PopupData.h"
#pragma strict_gs_check(on)
#pragma inline_depth(1)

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
        popup.first.AssignText((const wchar_t*)LocString(0x5b68a).GetText());
        *(unsigned char*)&popup.pad138 = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        ((ECBase::ECString&)popup.slots[0]).Assign(L"GUILogin.ErrorResult");
        sys->ShowPopup(&popup);
    }
    return false;
}


