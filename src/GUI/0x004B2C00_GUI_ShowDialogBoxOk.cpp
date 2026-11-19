// Candidate for 0x004B2C00 GUI::ShowDialogBoxOk.

namespace GUI {
class DragonAgeGUISystem;
}

class LocString {
public:
    int unk[10];
    void* SetStringId(unsigned int stringId);
};

namespace ECBase {
class ECString {
public:
    char unk[0x1c];
    void Assign(const wchar_t* s);
};
}

class PopupData {
public:
    PopupData();
    ~PopupData();
    LocString text;
};

namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPopup(void* popupData);
};
}

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
// FUNCTION: 0x004B2C00
void __stdcall ShowDialogBoxOk(unsigned int param_1)
{
    PopupData popup;
    LocString lstr[4];
    ECBase::ECString names[4];
    volatile char flagbuf[0x2c];
    popup.text.SetStringId(param_1);
    flagbuf[0] = 0;
    lstr[0].SetStringId(0x4f76b);
    names[0].Assign(L"GUI.DialogBoxClosed");
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        gui->ShowPopup(&popup);
    }
}
}
