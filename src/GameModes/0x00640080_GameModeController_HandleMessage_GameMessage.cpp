#include "GameModeController.h"
#include "GameMode.h"

#include "CClientExoApp.h"



namespace Messages {
__declspec(noinline) bool Send(void* param_1, void* param_2);
}


// FUNCTION: 0x00640080
bool GameModeController::HandleMessage_GameMessage(const ::Messages::GameMessage& messageRef)
{
    void* msg = (void*)&messageRef;
    void* gui = g_clientExoApp->guiSystem;
    bool handled = Messages::Send(msg, gui);
    if (!handled) {
        GameMode* mode = currentModeObject;
        if (mode != 0) {
            handled = Messages::Send(msg, mode);
        }
    }
    return handled;
}
