#include "GameModeController.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"

// FUNCTION: 0x00640140
bool GameModeController::HandleMessage_LoadGameMessage(const ::LoadGameMessage& message)
{
    IGUISystem* gui = g_clientExoApp->guiSystem;
    return Messages::Send((Messages::Message*)&message, (Messages::MessageReceiver*)gui);
}
