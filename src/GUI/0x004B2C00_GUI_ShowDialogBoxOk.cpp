// Candidate for 0x004B2C00 GUI::ShowDialogBoxOk.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// ECString supplies the VC8 standard wide-string definition.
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

namespace GUI {
#pragma strict_gs_check(on)
// FUNCTION: 0x004B2C00
void __stdcall ShowDialogBoxOk(unsigned int param_1)
{
    PopupData popup;
    popup.first.SetStringId(param_1);
    *(volatile char*)&popup.pad138 = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    ((ECBase::ECString&)popup.slots[0]).Assign(L"GUI.DialogBoxClosed");
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        gui->ShowPopup(&popup);
    }
}
}
