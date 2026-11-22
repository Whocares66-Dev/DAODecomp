// ECString supplies the VC8 standard wide-string definition.
#define STDWSTRING_H
#include "ECBase/ECString.h"
#include "PopupData.h"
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

class ContentManager {
public:
    char pad0[0x58];
    char field_0x58;
    char pad1[0x83];
    bool ShowInstallContentPopup();
};

#pragma strict_gs_check(on)
// FUNCTION: 0x004B2CE0
bool ContentManager::ShowInstallContentPopup()
{
    bool result = true;
    if (field_0x58 == 0) {
        PopupData popup;
        popup.first.SetStringId(0x6033e);
        *(char*)&popup.pad138 = 0;
        popup.locs28[0].SetStringId(0x61511);
        ((ECBase::ECString&)popup.slots[0]).Assign(L"PRCGUIShared.InstallContent 1");
        popup.locs28[1].SetStringId(0x61554);
        ((ECBase::ECString&)popup.slots[1]).Assign(L"PRCGUIShared.InstallContent 0");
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
