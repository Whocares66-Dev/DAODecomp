#include "GameModeController.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)





// FUNCTION: 0x00642AD0
void GameModeController::RegisterMessageHandlers()
{
    GameModeController* self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_GameMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_ShutDownToStartMenuMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_GUIMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_SetGameModeMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_TakeScreenshotMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_OpenConsoleMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_PauseMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_UnpauseMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_UserTogglePauseMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_SaveGameMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_LoadGameMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_RawInputMessage();
}
