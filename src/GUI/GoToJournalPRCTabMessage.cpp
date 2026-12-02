#include "GUI/GoToJournalPRCTabMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToJournalPRCTabMessage::s_classInfo = {-1, 0};

// From
// src/GUI/0x00605A60_GUI_GoToJournalPRCTabMessage_GoToJournalPRCTabMessage.cpp
// FUNCTION: 0x00605A60
GUI::GoToJournalPRCTabMessage::GoToJournalPRCTabMessage()
{
}

// From
// src/GUI/0x00605AC0_GUI_GoToJournalPRCTabMessage_GoToJournalPRCTabMessage.cpp
// FUNCTION: 0x00605AC0
GUI::GoToJournalPRCTabMessage::GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage &other)
    : Messages::Message(other), name(other.name)
{
}

// From src/GUI/0x00607600_GUI_GoToJournalPRCTabMessage_CreateDefault.cpp
// FUNCTION: 0x00607600
void *GUI::GoToJournalPRCTabMessage::Create()
{
    return new GoToJournalPRCTabMessage();
}

// From src/GUI/0x00609360_GUI_GoToJournalPRCTabMessage_GetType.cpp
// FUNCTION: 0x00609360
void *GUI::GoToJournalPRCTabMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609390_GUI_GoToJournalPRCTabMessage_Clone.cpp
// FUNCTION: 0x00609390
void *GUI::GoToJournalPRCTabMessage::Clone()
{
    return new GoToJournalPRCTabMessage(*this);
}

// From src/GUI/0x00609400_GUI_GoToJournalPRCTabMessage_InitType.cpp
// FUNCTION: 0x00609400
void GUI::GoToJournalPRCTabMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609420_GUI_GoToJournalPRCTabMessage_GetName.cpp
// FUNCTION: 0x00609420
void *GUI::GoToJournalPRCTabMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToJournalPRCTabMessage");
    return &s_name;
}
