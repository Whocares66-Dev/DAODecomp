#include "Messages/DataStream.h"
#include "GUI/GoToLevelUpMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToLevelUpMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToLevelUpMessage::GetType::s_guard;

// From src/GUI/0x006076F0_GUI_GoToLevelUpMessage_CreateDefault.cpp
// FUNCTION: 0x006076F0
void *GUI::GoToLevelUpMessage::Create()
{
    return new GoToLevelUpMessage();
}

// From src/GUI/0x006095C0_GUI_GoToLevelUpMessage_GetType.cpp
// FUNCTION: 0x006095C0
void *GUI::GoToLevelUpMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006095F0_GUI_GoToLevelUpMessage_Clone.cpp
// FUNCTION: 0x006095F0
void *GUI::GoToLevelUpMessage::Clone()
{
    return new GoToLevelUpMessage(*this);
}

// From src/GUI/0x00609660_GUI_GoToLevelUpMessage_InitType.cpp
// FUNCTION: 0x00609660
void GUI::GoToLevelUpMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609680_GUI_GoToLevelUpMessage_Read.cpp
// FUNCTION: 0x00609680
void GUI::GoToLevelUpMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadUInt32(&this->creatureId);
    ((Messages::DataStream *)ar)->ReadBool(&this->preferControlledCreature);
}

// From src/GUI/0x006096B0_GUI_GoToLevelUpMessage_GetName.cpp
// FUNCTION: 0x006096B0
void *GUI::GoToLevelUpMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToLevelUpMessage");
    return &s_name;
}
