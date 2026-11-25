#include "GameModeGUI.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
// The exe calls empty() out of line (0x0086BEE0, one folded COMDAT for vectors of 4-byte elements).
template<> bool std::vector<unsigned int>::empty() const;

// FUNCTION: 0x0060FB50
bool GUI::DragonAgeGUISystem::HandleMessage_DialogBoxClosedMessage(const ::GUI::DialogBoxClosedMessage& message)
{
    unsigned int id = 0x1e;
    fullScreens.RemoveValue(id);
    if (fullScreens.empty()) {
        GameModeGUI* gui = static_cast<GameModeGUI*>(g_clientExoApp->gameModeController->modes[3]);
        if (gui != 0) {
            gui->SetFinished();
        }
    }
    dialogBoxUp = false;
    return true;
}
