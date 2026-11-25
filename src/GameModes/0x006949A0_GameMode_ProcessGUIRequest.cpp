namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPendingDialogBox();
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

#include "GameMode.h"

// FUNCTION: 0x006949A0
void GameMode::ProcessGUIRequest()
{
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        gui->ShowPendingDialogBox();
    }
}
