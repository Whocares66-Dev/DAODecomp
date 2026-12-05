// The original translation unit of the object 0x00607020..0x006085D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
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

// From src/GUI/0x006084A0_GUI_HideInventoryGUIMessage_GetType.cpp
// FUNCTION: 0x006084A0
void *GUI::HideInventoryGUIMessage::GetType()
{
    if ((GUI::HideInventoryGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideInventoryGUIMessage::GetType::s_guard = GUI::HideInventoryGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006084D0_GUI_HideInventoryGUIMessage_Clone.cpp
// FUNCTION: 0x006084D0
void *GUI::HideInventoryGUIMessage::Clone()
{
    return new HideInventoryGUIMessage(*this);
}

// From src/GUI/0x00608540_GUI_HideInventoryGUIMessage_InitType.cpp
// FUNCTION: 0x00608540
void GUI::HideInventoryGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608560_GUI_HideInventoryGUIMessage_GetName.cpp
// FUNCTION: 0x00608560
void *GUI::HideInventoryGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideInventoryGUIMessage");
    return &s_name;
}
