#include "ShutDownToStartMenuMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShutDownToStartMenuMessage::s_classInfo = {-1, 0};
unsigned int ShutDownToStartMenuMessage::GetType::s_guard;

// From src/Messaging/0x0063FED0_ShutDownToStartMenuMessage_GetType.cpp
// FUNCTION: 0x0063FED0
void *ShutDownToStartMenuMessage::GetType()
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

// From src/Messaging/0x00775390_ShutDownToStartMenuMessage_InitType.cpp
// FUNCTION: 0x00775390
void ShutDownToStartMenuMessage::InitType()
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

// From src/Messaging/0x00778FC0_ShutDownToStartMenuMessage_Create.cpp
// FUNCTION: 0x00778FC0
void *ShutDownToStartMenuMessage::Create()
{
    return new ShutDownToStartMenuMessage();
}

// From src/Messaging/0x0077F140_ShutDownToStartMenuMessage_Clone.cpp
// FUNCTION: 0x0077F140
void *ShutDownToStartMenuMessage::Clone()
{
    return new ShutDownToStartMenuMessage(*this);
}

// From src/Messaging/0x0077F1B0_ShutDownToStartMenuMessage_GetName.cpp
// FUNCTION: 0x0077F1B0
void *ShutDownToStartMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"ShutDownToStartMenuMessage");
    return &s_name;
}
