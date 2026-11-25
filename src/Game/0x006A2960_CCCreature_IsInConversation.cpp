#include "CCCreature.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "GameModeDialog.h"

// FUNCTION: 0x006A2960
bool CCCreature::IsInConversation()
{
    bool result = false;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    GameMode* mode = gmc->currentModeObject;
    if (mode != 0 && mode->modeNumber == 4)
    {
        unsigned int id = CGameObject_data.Get();
        GameModeDialog* dlg = static_cast<GameModeDialog*>(gmc->modes[4]);
        result = dlg->IsParticipant(id);
    }
    return result;
}