#include "GameModeController.h"
#include "GameMode.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"

// FUNCTION: 0x00640160
bool GameModeController::HandleMessage_SelectNextCharacterMessage(const ::SelectNextCharacterMessage& message)
{
    bool handled = Messages::Send((Messages::Message*)&message, (Messages::MessageReceiver*)currentModeObject);
    if (handled || currentModeObject == 0) {
        return handled;
    }
    return Messages::Send((Messages::Message*)&message, (Messages::MessageReceiver*)g_clientExoApp->GetGUISystem());
}
