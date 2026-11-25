#include "GUI/DragonAgeGUISystem.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)




// FUNCTION: 0x00616780
void GUI::DragonAgeGUISystem::RegisterMessageHandlers()
{
    DragonAgeGUISystem* self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_InvokeCallbackMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideGUIScreenMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_PopGUIScreenMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_PushGUIScreenMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_SetFullScreenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ToggleMainInterfaceMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideFullScreenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ToggleFullScreenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_DisplayLastFullScreenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_CycleFullScreenGUIRightMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_CycleFullScreenGUILeftMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_DisplayContextMenuMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideContextMenuMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowInventoryGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideInventoryGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowJournalGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideJournalGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowCharGenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideCharGenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowCraftingGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideCraftingGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowContainerGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideContainerGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_UpdateFloatyLayerStageSizeMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToQuestMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToCodexMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToJournalPRCTabMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToItemMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToLevelUpMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToGuiWithFollowerMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToStoreMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToForumsMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToOnlineProfileMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToForgotPasswordMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowDialogBoxMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowItemSplitDialogMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_SetSoundSetMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_TestSoundSetMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_StartDraggingMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_StopDraggingMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_DialogBoxClosedMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ForceInventoryRefreshMessage();
}
