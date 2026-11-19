namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPopup(void* popupData);
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
    char pad[0x1c];
};
}

class LocString {
public:
    void* SetStringId(unsigned int stringId);
    int unk[10];
};

class PopupData : public LocString {
public:
    PopupData();
    ~PopupData();
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;
extern wchar_t DAT_00AEE7CC[];
extern wchar_t DAT_00AEB32C[];

class DADM {
public:
    void ShowDownloadFailedPopup();
};

// FUNCTION: 0x004B2DF0
void DADM::ShowDownloadFailedPopup()
{
    PopupData popup;
    LocString s1;
    LocString s2[3];
    ECBase::ECString e1;
    ECBase::ECString e2[3];
    char buf[0x2c];

    popup.SetStringId(0x61484);
    *(volatile char*)buf = 0;
    s1.SetStringId(0x4f76b);
    e1.Assign(DAT_00AEE7CC);
    s2[0].SetStringId(0x4f76c);
    e2[0].Assign(DAT_00AEB32C);
    if (g_clientExoApp != 0) {
        GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            gui->ShowPopup(&popup);
        }
    }
}
