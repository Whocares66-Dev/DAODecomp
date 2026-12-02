#include "AttachRuneToItemMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AttachRuneToItemMessage::s_classInfo = {-1, 0};
unsigned int AttachRuneToItemMessage::GetType::s_guard;

// From src/Messaging/0x00606260_AttachRuneToItemMessage_GetType.cpp
// FUNCTION: 0x00606260
void *AttachRuneToItemMessage::GetType()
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

// From src/Messaging/0x006062A0_AttachRuneToItemMessage_InitType.cpp
// FUNCTION: 0x006062A0
void AttachRuneToItemMessage::InitType()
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

// From src/Messaging/0x00607C30_AttachRuneToItemMessage_Create.cpp
// FUNCTION: 0x00607C30
void *AttachRuneToItemMessage::Create()
{
    return new AttachRuneToItemMessage();
}

// From src/Messaging/0x0060AAE0_AttachRuneToItemMessage_Clone.cpp
// FUNCTION: 0x0060AAE0
void *AttachRuneToItemMessage::Clone()
{
    return new AttachRuneToItemMessage(*this);
}

// From src/Messaging/0x0060AB50_AttachRuneToItemMessage_GetName.cpp
// FUNCTION: 0x0060AB50
void *AttachRuneToItemMessage::GetName()
{
    static ECBase::ECString s_name(L"AttachRuneToItemMessage");
    return &s_name;
}
