#include "GameModeController.h"
#include "CClientExoApp.h"
#include "SaveLoadProxy.h"
#include "MessageRegistry.h"

// FUNCTION: 0x00640140
bool GameModeController::HandleMessage_LoadGameMessage(const ::LoadGameMessage& message)
{
    SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
    return Messages::Send((Messages::Message*)&message, (Messages::MessageReceiver*)proxy);
}
