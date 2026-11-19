namespace ECBase {
class ECString {
public:
    int pad0[7];
    void Assign(const wchar_t* s);
};
}

class LocString {
public:
    int pad0[10];
    void* SetStringId(unsigned int stringId);
};

class PopupData : public LocString {
public:
    LocString loc2c;
    LocString loc54[3];
    ECBase::ECString ecCC;
    ECBase::ECString ecE8[3];
    bool flag13c;
    char pad2[0x28];
    PopupData();
    ~PopupData();
};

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

// FUNCTION: 0x00621DA0
bool GUI::GUICommunityFeatures::HandleMessage_DeleteSelectedScreenshotsMessage(void* message)
{
    PopupData popup;

    if (field174 == 0) {
        popup.SetStringId(0x5cf9e);
        popup.flag13c = false;
        popup.loc2c.SetStringId(0x4f76b);
        popup.ecCC.Assign(L"GUI.DialogBoxClosed");
    } else {
        popup.SetStringId(0x5cf9f);
        popup.flag13c = false;
        popup.loc2c.SetStringId(0x4f770);
        popup.ecCC.Assign(L"GUICommunityFeatures.GUICanDeleteSS 1");
        popup.loc54[0].SetStringId(0x4f771);
        popup.ecE8[0].Assign(L"GUICommunityFeatures.GUICanDeleteSS 0");
    }
    GUI::DragonAgeGUISystem* sys = g_clientExoApp->guiSystem;
    if (sys != 0) {
        sys->ShowPopup(&popup);
    }
    return true;
}
