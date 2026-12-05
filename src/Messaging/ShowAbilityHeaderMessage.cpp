#include "PCH/GUIPCH.h"
#include "ShowAbilityHeaderMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo ShowAbilityHeaderMessage::s_classInfo = {-1, 0};
unsigned int ShowAbilityHeaderMessage::GetType::s_guard;

// From src/Messaging/0x00775A50_ShowAbilityHeaderMessage_GetType.cpp
// FUNCTION: 0x00775A50
void *ShowAbilityHeaderMessage::GetType()
{
    if ((ShowAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        ShowAbilityHeaderMessage::GetType::s_guard = ShowAbilityHeaderMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775A90_ShowAbilityHeaderMessage_InitType.cpp
// FUNCTION: 0x00775A90
void ShowAbilityHeaderMessage::InitType()
{
    if ((ShowAbilityHeaderMessage::GetType::s_guard & 1) == 0)
    {
        ShowAbilityHeaderMessage::GetType::s_guard = ShowAbilityHeaderMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077FA20_ShowAbilityHeaderMessage_Clone.cpp
// FUNCTION: 0x0077FA20
void *ShowAbilityHeaderMessage::Clone()
{
    return new ShowAbilityHeaderMessage(*this);
}

// From src/Messaging/0x0077FA90_ShowAbilityHeaderMessage_GetName.cpp
// FUNCTION: 0x0077FA90
void *ShowAbilityHeaderMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowAbilityHeaderMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowAbilityHeaderMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAbilityHeaderMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAbilityHeaderMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowAbilityHeaderMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00775A20
void ShowAbilityHeaderMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt16(&abilityHeaderId);
    input->ReadUInt8(&abilityType);
}
