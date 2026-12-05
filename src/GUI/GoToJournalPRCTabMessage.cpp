#include "PCH/GUIPCH.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToJournalPRCTabMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToJournalPRCTabMessage::GetType::s_guard;

// From src/GUI/0x00609360_GUI_GoToJournalPRCTabMessage_GetType.cpp
// FUNCTION: 0x00609360
void *GUI::GoToJournalPRCTabMessage::GetType()
{
    if ((GUI::GoToJournalPRCTabMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToJournalPRCTabMessage::GetType::s_guard = GUI::GoToJournalPRCTabMessage::GetType::s_guard | 1;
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

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void GUI::GoToJournalPRCTabMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
