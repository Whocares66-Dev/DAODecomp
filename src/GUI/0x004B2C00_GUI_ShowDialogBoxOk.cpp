// Candidate for 0x004B2C00 GUI::ShowDialogBoxOk.

#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// ECString supplies the VC8 standard wide-string definition.
#include "PopupData.h"



extern CClientExoApp* g_clientExoApp;

namespace GUI {
// FUNCTION: 0x004B2C00
void __stdcall ShowDialogBoxOk(unsigned int param_1)
{
    PopupData popup;
    popup.first.SetStringId(param_1);
    *(volatile char*)&popup.pad138 = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    ((ECBase::ECString&)popup.slots[0]).Assign(L"GUI.DialogBoxClosed");
    GUI::DragonAgeGUISystem* gui = (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
    if (gui != 0) {
        gui->ShowPopup(&popup);
    }
}
}
