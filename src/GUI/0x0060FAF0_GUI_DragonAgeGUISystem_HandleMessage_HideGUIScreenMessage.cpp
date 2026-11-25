#include "GameModeGUI.h"
#include "GameModeController.h"
#include "CClientExoApp.h"
#include "HideGUIScreenMessage.h"
#include "GUI/DragonAgeGUISystem.h"
// The exe calls empty() out of line (0x0086BEE0, one folded COMDAT for vectors of 4-byte elements).
template<> bool std::vector<unsigned int>::empty() const;

// FUNCTION: 0x0060FAF0
bool GUI::DragonAgeGUISystem::HandleMessage_HideGUIScreenMessage(const ::HideGUIScreenMessage& message)
{
    int id = SceneIdByName(message.screenNameStr);
    if (id != -1) {
        HideAndUnstack(id);
        if (fullScreens.empty()) {
            GameModeGUI* gui = static_cast<GameModeGUI*>(g_clientExoApp->gameModeController->modes[3]);
            if (gui != 0) {
                gui->SetFinished();
                return true;
            }
        }
    }
    return false;
}
