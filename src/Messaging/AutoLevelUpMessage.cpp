#include "AutoLevelUpMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AutoLevelUpMessage::s_classInfo = {-1, 0};
int AutoLevelUpMessage::GetType::s_guard;

// From src/Messaging/0x0064DC30_AutoLevelUpMessage_AutoLevelUpMessage.cpp
// FUNCTION: 0x0064DC30
AutoLevelUpMessage::AutoLevelUpMessage(int value)
{
    this->value = value;
}

// From src/Messaging/0x0064DC50_AutoLevelUpMessage_GetType.cpp
// FUNCTION: 0x0064DC50
void *AutoLevelUpMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064DC90_AutoLevelUpMessage_InitType.cpp
// FUNCTION: 0x0064DC90
void AutoLevelUpMessage::InitType()
{
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        AutoLevelUpMessage::GetType::s_guard = AutoLevelUpMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00652650_AutoLevelUpMessage_Clone.cpp
// FUNCTION: 0x00652650
void *AutoLevelUpMessage::Clone()
{
    return new AutoLevelUpMessage(*this);
}

// From src/Messaging/0x006526C0_AutoLevelUpMessage_GetName.cpp
// FUNCTION: 0x006526C0
void *AutoLevelUpMessage::GetName()
{
    static ECBase::ECString s_name(L"AutoLevelUpMessage");
    return &s_name;
}

// From src/Messaging/0x007FC7B0_AutoLevelUpMessage_Create.cpp
// FUNCTION: 0x007FC7B0
void *AutoLevelUpMessage::Create()
{
    return new AutoLevelUpMessage();
}
