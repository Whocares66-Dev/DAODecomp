#include "GameModeController.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"

// FUNCTION: 0x006400E0
bool GameModeController::HandleMessage_GUIMessage(const ::GUI::GUIMessage& message)
{
    IGUISystem* gui = g_clientExoApp->guiSystem;
    return Messages::Send((Messages::Message*)&message, (Messages::MessageReceiver*)gui);
}
