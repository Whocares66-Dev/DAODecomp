#include "GameModeGUI.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/ShowDialogBoxMessage.h"  // verified class header (tools/adopt.py)
#include "CClientExoApp.h"
#include "MessageRegistry.h"

// FUNCTION: 0x0060BA80
bool GUI::DragonAgeGUISystem::ShowPendingDialogBox()
{
    GameModeGUI* gm;
    bool result = false;
    if (popupPending) {
        result = true;
        popupPending = false;
        dialogBoxUp = true;
        GameModeController* gmc = g_clientExoApp->gameModeController;
        int mode = gmc->currentMode;
        if (mode != 3 && mode != 8 && mode != 0xb && mode != 2) {
            g_clientExoApp->SetGameMode(3, 0, 0);
            gmc = g_clientExoApp->gameModeController;
            gm = static_cast<GameModeGUI*>(gmc->modes[3]);
            if (gm)
                gm->SetScreen(0x1e);
        }
        GUI::ShowDialogBoxMessage msg;
        Messages::Send(&msg, this);
    }
    return result;
}
