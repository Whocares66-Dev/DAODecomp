#include "GameModeGUI.h"
#include "GameModeCharGen.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"
#include "SaveGame.h"
#include "CClientExoApp.h"

// FUNCTION: 0x0060B200
void GUI::DragonAgeGUISystem::FinishFullScreenGUIForMode()
{
    GameModeController* gmc = g_clientExoApp->gameModeController;
    switch (gmc->currentMode) {
    case 3: {
        GameModeGUI* gui = static_cast<GameModeGUI*>(gmc->modes[3]);
        if (gui != 0) {
            gui->SetFinished();
        }
        break;
    }
    case 0xb: {
        GameModeCharGen* cg = static_cast<GameModeCharGen*>(gmc->modes[0xb]);
        if (cg != 0) {
            SaveGame* sg = g_clientExoApp->saveGame;
            if (sg != 0 && sg->CreateCharacterFolder()) {
                cg->RefreshPaperdoll();
                cg->SetFinished();
            }
        }
        break;
    }
    }
}
