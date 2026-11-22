#include "ECBase/ECString.h"
// ECString supplies the VC2005 std::wstring used by PopupData.
#define STDWSTRING_H
#include "PopupData.h"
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
extern wchar_t DAT_00AEE7CC[];
extern wchar_t DAT_00AEB32C[];

class DADM {
public:
    void ShowDownloadFailedPopup();
};

#pragma strict_gs_check(on)
// FUNCTION: 0x004B2DF0
void DADM::ShowDownloadFailedPopup()
{
    PopupData popup;

    popup.first.SetStringId(0x61484);
    *(volatile char*)&popup.pad138 = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    ((ECBase::ECString&)popup.slots[0]).Assign(DAT_00AEE7CC);
    popup.locs28[1].SetStringId(0x4f76c);
    ((ECBase::ECString&)popup.slots[1]).Assign(DAT_00AEB32C);
    if (g_clientExoApp != 0) {
        GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            gui->ShowPopup(&popup);
        }
    }
}
