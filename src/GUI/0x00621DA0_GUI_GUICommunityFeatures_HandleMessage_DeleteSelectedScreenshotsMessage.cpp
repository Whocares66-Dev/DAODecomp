#include <ECBase/ECString.h>
#define STDWSTRING_H
#include <PopupData.h>

namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPopup(void* popupData);
};

class GUICommunityFeatures {
public:
    char pad0[0x174];
    int field174;
    bool HandleMessage_DeleteSelectedScreenshotsMessage(void* message);
};
}

class ClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern ClientExoApp* g_clientExoApp;

#pragma strict_gs_check(on)
// FUNCTION: 0x00621DA0
bool GUI::GUICommunityFeatures::HandleMessage_DeleteSelectedScreenshotsMessage(void* message)
{
    PopupData popup;

    if (field174 == 0) {
        popup.first.SetStringId(0x5cf9e);
        *(unsigned char*)&popup.pad138 = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        ((ECBase::ECString&)popup.slots[0]).Assign(L"GUI.DialogBoxClosed");
    } else {
        popup.first.SetStringId(0x5cf9f);
        *(unsigned char*)&popup.pad138 = 0;
        popup.locs28[0].SetStringId(0x4f770);
        ((ECBase::ECString&)popup.slots[0]).Assign(L"GUICommunityFeatures.GUICanDeleteSS 1");
        popup.locs28[1].SetStringId(0x4f771);
        ((ECBase::ECString&)popup.slots[1]).Assign(L"GUICommunityFeatures.GUICanDeleteSS 0");
    }
    GUI::DragonAgeGUISystem* sys = g_clientExoApp->guiSystem;
    if (sys != 0) {
        sys->ShowPopup(&popup);
    }
    return true;
}

