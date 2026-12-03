// The original translation unit of the object 0x006073C0..0x00607A20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x006073C0..0x00607A20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/ShowContainerGUIMessage.h"
#include "ECBase/ECString.h"
#include "GUI/HideContainerGUIMessage.h"
#include "Messages/DataStream.h"
#include "GUI/UpdateFloatyLayerStageSizeMessage.h"
#include "GUI/GoToQuestMessage.h"
#include "GUI/GoToCodexMessage.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "GUI/GoToItemMessage.h"
#include "GUI/GoToLevelUpMessage.h"
#include "GUI/GoToGuiWithFollowerMessage.h"
#include "VC8StringOperations.h"
#include "GUI/GoToStoreMessage.h"
#include "GUI/GoToForumsMessage.h"
#include "GUI/GoToOnlineProfileMessage.h"
#include "GUI/GoToForgotPasswordMessage.h"
#include "GUI/ShowDialogBoxMessage.h"
#include "GUI/ShowItemSplitDialogMessage.h"

// From src/GUI/0x006073C0_GUI_ShowContainerGUIMessage_Create.cpp
// FUNCTION: 0x006073C0
Messages::Message *GUI::ShowContainerGUIMessage::Create()
{
    return new ShowContainerGUIMessage();
}

// From src/GUI/0x00607440_GUI_HideContainerGUIMessage_Create.cpp
// FUNCTION: 0x00607440
Messages::Message *GUI::HideContainerGUIMessage::Create()
{
    return new HideContainerGUIMessage();
}

// From src/GUI/0x006074A0_GUI_UpdateFloatyLayerStageSizeMessage_Create.cpp
// FUNCTION: 0x006074A0
GUI::UpdateFloatyLayerStageSizeMessage *GUI::UpdateFloatyLayerStageSizeMessage::Create()
{
    return new UpdateFloatyLayerStageSizeMessage();
}

// From src/GUI/0x00607520_GUI_GoToQuestMessage_CreateDefault.cpp
// FUNCTION: 0x00607520
void *GUI::GoToQuestMessage::Create()
{
    return new GoToQuestMessage();
}

// From src/GUI/0x00607590_GUI_GoToCodexMessage_CreateDefault.cpp
// FUNCTION: 0x00607590
void *GUI::GoToCodexMessage::Create()
{
    return new GoToCodexMessage();
}

// From src/GUI/0x00607600_GUI_GoToJournalPRCTabMessage_CreateDefault.cpp
// FUNCTION: 0x00607600
void *GUI::GoToJournalPRCTabMessage::Create()
{
    return new GoToJournalPRCTabMessage();
}

// From src/GUI/0x00607670_GUI_GoToItemMessage_CreateDefault.cpp
// FUNCTION: 0x00607670
void *GUI::GoToItemMessage::Create()
{
    return new GoToItemMessage();
}

// From src/GUI/0x006076F0_GUI_GoToLevelUpMessage_CreateDefault.cpp
// FUNCTION: 0x006076F0
void *GUI::GoToLevelUpMessage::Create()
{
    return new GoToLevelUpMessage();
}

// FUNCTION: 0x00607770
void *GUI::GoToGuiWithFollowerMessage::Create()
{
    return new GoToGuiWithFollowerMessage();
}

// From src/GUI/0x006077E0_GUI_GoToStoreMessage_CreateDefault.cpp
// FUNCTION: 0x006077E0
void *GUI::GoToStoreMessage::Create()
{
    return new GoToStoreMessage();
}

// From src/GUI/0x00607840_GUI_GoToForumsMessage_CreateDefault.cpp
// FUNCTION: 0x00607840
void *GUI::GoToForumsMessage::Create()
{
    return new GoToForumsMessage();
}

// From src/GUI/0x006078A0_GUI_GoToOnlineProfileMessage_CreateDefault.cpp
// FUNCTION: 0x006078A0
GUI::GoToOnlineProfileMessage *GUI::GoToOnlineProfileMessage::Create()
{
    return new GoToOnlineProfileMessage();
}

// From src/GUI/0x00607900_GUI_GoToForgotPasswordMessage_CreateDefault.cpp
// FUNCTION: 0x00607900
void *__cdecl GUI::GoToForgotPasswordMessage::Create(void)
{
    return new GoToForgotPasswordMessage();
}

// From src/GUI/0x00607960_GUI_ShowDialogBoxMessage_CreateDefault.cpp
// FUNCTION: 0x00607960
void *GUI::ShowDialogBoxMessage::Create()
{
    return new ShowDialogBoxMessage;
}

// From src/GUI/0x006079C0_GUI_ShowItemSplitDialogMessage_CreateDefault.cpp
// FUNCTION: 0x006079C0
void *GUI::ShowItemSplitDialogMessage::Create()
{
    return new GUI::ShowItemSplitDialogMessage();
}

// the exe folds this body with GUI::GoToLevelUpMessage::Read (0x00609680)
void GUI::ShowContainerGUIMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadUInt32(&container);
    ((Messages::DataStream *)stream)->ReadBool(reinterpret_cast<bool *>(&canAddItems));
}
