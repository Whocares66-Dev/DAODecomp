#include "Messages/DataStream.h"
#include "GUI/GoToQuestMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToQuestMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToQuestMessage::GetType::s_guard;

// From src/GUI/0x006058C0_GUI_GoToQuestMessage_GoToQuestMessage.cpp
// FUNCTION: 0x006058C0
GUI::GoToQuestMessage::GoToQuestMessage()
{
    flag = 0;
}

// From src/GUI/0x00605920_GUI_GoToQuestMessage_GoToQuestMessage.cpp
// FUNCTION: 0x00605920
GUI::GoToQuestMessage::GoToQuestMessage(const GoToQuestMessage &other)
    : Messages::Message(other), text(other.text), flag(other.flag)
{
}

// From src/GUI/0x00607520_GUI_GoToQuestMessage_CreateDefault.cpp
// FUNCTION: 0x00607520
void *GUI::GoToQuestMessage::Create()
{
    return new GoToQuestMessage();
}

// From src/GUI/0x006090B0_GUI_GoToQuestMessage_GetType.cpp
// FUNCTION: 0x006090B0
void *GUI::GoToQuestMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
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
