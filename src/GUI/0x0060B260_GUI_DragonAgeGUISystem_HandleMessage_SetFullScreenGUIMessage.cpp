#include "WorldMap.h"
#include "GameModeGUI.h"
#include "GameModeController.h"
#include "CClientExoApp.h"
#include "SetFullScreenGUIMessage.h"
#include "GUI/DragonAgeGUISystem.h"

// FUNCTION: 0x0060B260
bool GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage(const ::SetFullScreenGUIMessage& message)
{
    int screenId = SceneIdByName(message.name);
    if (screenId != -1) {
        WorldMap* worldMap = g_clientExoApp->GetWorldMap();
        if (screenId == 0x10 && worldMap != 0) {
            if (worldMap->GetGuiStatus() == 0) {
                return true;
            }
        }
        g_clientExoApp->SetGameMode(3, 0, 0);
        GameModeGUI* gm = static_cast<GameModeGUI*>(g_clientExoApp->gameModeController->modes[3]);
        if (gm != 0) {
            gm->SetScreen(screenId);
        }
    } else {
        PopAllFullScreens();
    }
    return true;
}
