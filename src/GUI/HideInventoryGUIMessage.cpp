// The original translation unit of the object 0x00607020..0x006072E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/HideInventoryGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::HideInventoryGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::HideInventoryGUIMessage::GetType::s_guard;

#include "GUI/ShowJournalGUIMessage.h"

namespace Messages
{
extern int s_classInfo[1];

}

#include "GUI/HideJournalGUIMessage.h"

#include "GUI/ShowConversationGUIMessage.h"

#include "GUI/HideConversationGUIMessage.h"

#include "GUI/ShowCharGenGUIMessage.h"
#include "Messages/DataStream.h"

#include "GUI/HideCharGenGUIMessage.h"

void *operator new(unsigned int size);

// From src/GUI/0x00607020_GUI_HideInventoryGUIMessage_Create.cpp
// FUNCTION: 0x00607020
Messages::Message *GUI::HideInventoryGUIMessage::Create()
{
    return new HideInventoryGUIMessage();
}

// From src/GUI/0x00607080_GUI_ShowJournalGUIMessage_Create.cpp
// FUNCTION: 0x00607080
Messages::Message *GUI::ShowJournalGUIMessage::Create()
{
    return new GUI::ShowJournalGUIMessage();
}

// From src/GUI/0x006070E0_GUI_HideJournalGUIMessage_Create.cpp
// FUNCTION: 0x006070E0
Messages::Message *GUI::HideJournalGUIMessage::Create()
{
    return new HideJournalGUIMessage();
}

// From src/GUI/0x00607140_GUI_ShowConversationGUIMessage_Create.cpp
// FUNCTION: 0x00607140
Messages::Message *GUI::ShowConversationGUIMessage::Create()
{
    return new ShowConversationGUIMessage();
}

// From src/GUI/0x006071A0_GUI_HideConversationGUIMessage_Create.cpp
// FUNCTION: 0x006071A0
Messages::Message *GUI::HideConversationGUIMessage::Create()
{
    return new HideConversationGUIMessage();
}

// From src/GUI/0x00607200_GUI_ShowCharGenGUIMessage_Create.cpp
// FUNCTION: 0x00607200
Messages::Message *GUI::ShowCharGenGUIMessage::Create()
{
    return new ShowCharGenGUIMessage();
}

// From src/GUI/0x00607280_GUI_HideCharGenGUIMessage_Create.cpp
// FUNCTION: 0x00607280
GUI::HideCharGenGUIMessage *GUI::HideCharGenGUIMessage::Create()
{
    return new HideCharGenGUIMessage();
}
