#include "HideFloatyMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideFloatyMessage::s_classInfo = {-1, 0};
unsigned int HideFloatyMessage::GetType::s_guard;

// From src/Messaging/0x007750F0_HideFloatyMessage_GetType.cpp
// FUNCTION: 0x007750F0
void *HideFloatyMessage::GetType()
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

// From src/Messaging/0x00775130_HideFloatyMessage_InitType.cpp
// FUNCTION: 0x00775130
void HideFloatyMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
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

// From src/Messaging/0x00778CE0_HideFloatyMessage_Create.cpp
// FUNCTION: 0x00778CE0
void *HideFloatyMessage::Create()
{
    return new HideFloatyMessage();
}

// From src/Messaging/0x0077ECE0_HideFloatyMessage_Clone.cpp
// FUNCTION: 0x0077ECE0
void *HideFloatyMessage::Clone()
{
    return new HideFloatyMessage(*this);
}

// From src/Messaging/0x0077ED50_HideFloatyMessage_GetName.cpp
// FUNCTION: 0x0077ED50
void *HideFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"HideFloatyMessage");
    return &s_name;
}
