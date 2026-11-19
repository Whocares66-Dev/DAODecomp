namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPopup(void* popupData);
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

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

class PopupData {
public:
    PopupData();
    ~PopupData();
    LocString a;
    LocString b;
    LocString c;
    char pad1[0xcc - 0x54 - 0x28];
    ECBase::ECString d;
    ECBase::ECString e;
    char pad2[0x13c - 0x104];
    char flag;
    char pad3[0x168 - 0x13d];
};

class ContentManager {
public:
    char pad0[0x58];
    char field_0x58;
    char pad1[0x83];
    bool ShowInstallContentPopup();
};

// FUNCTION: 0x004B2CE0
bool ContentManager::ShowInstallContentPopup()
{
    bool result = true;
    if (field_0x58 == 0) {
        PopupData popup;
        popup.a.SetStringId(0x6033e);
        popup.flag = 0;
        popup.b.SetStringId(0x61511);
        popup.d.Assign(L"PRCGUIShared.InstallContent 1");
        popup.c.SetStringId(0x61554);
        popup.e.Assign(L"PRCGUIShared.InstallContent 0");
        if (g_clientExoApp != 0) {
            GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
            if (gui != 0) {
                result = gui->ShowPopup(&popup);
                field_0x58 = 1;
            }
        }
    }
    return result;
}
