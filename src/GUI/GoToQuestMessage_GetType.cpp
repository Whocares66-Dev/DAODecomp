// The original translation unit of the object 0x006090B0..0x00609210 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Messages/DataStream.h"
#include "GUI/GoToQuestMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToQuestMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToQuestMessage::GetType::s_guard;

// From src/GUI/0x006090B0_GUI_GoToQuestMessage_GetType.cpp
// FUNCTION: 0x006090B0
void *GUI::GoToQuestMessage::GetType()
{
    if ((GUI::GoToQuestMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToQuestMessage::GetType::s_guard = GUI::GoToQuestMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006090E0_GUI_GoToQuestMessage_Clone.cpp
// FUNCTION: 0x006090E0
void *GUI::GoToQuestMessage::Clone()
{
    return new GoToQuestMessage(*this);
}

// From src/GUI/0x00609150_GUI_GoToQuestMessage_InitType.cpp
// FUNCTION: 0x00609150
void GUI::GoToQuestMessage::InitType()
{
    if ((GetTypeGuard::s_guard & 1) == 0)
    {
        GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609170_GUI_GoToQuestMessage_Read.cpp
// FUNCTION: 0x00609170
void GUI::GoToQuestMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadString(&this->text);
    ((Messages::DataStream *)ar)->ReadBool(&this->flag);
}

// From src/GUI/0x006091A0_GUI_GoToQuestMessage_GetName.cpp
// FUNCTION: 0x006091A0
void *GUI::GoToQuestMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToQuestMessage");
    return &s_name;
}
