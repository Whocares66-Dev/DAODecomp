#include "RequestTargetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RequestTargetMessage::s_classInfo = {-1, 0};
unsigned int RequestTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772580_RequestTargetMessage_GetType.cpp
// FUNCTION: 0x00772580
void *RequestTargetMessage::GetType()
{
    if ((RequestTargetMessage::GetType::s_guard & 1) == 0)
    {
        RequestTargetMessage::GetType::s_guard = RequestTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007725C0_RequestTargetMessage_InitType.cpp
// FUNCTION: 0x007725C0
void RequestTargetMessage::InitType()
{
    if ((RequestTargetMessage::GetType::s_guard & 1) == 0)
    {
        RequestTargetMessage::GetType::s_guard = RequestTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007760F0_RequestTargetMessage_Create.cpp
// FUNCTION: 0x007760F0
void *RequestTargetMessage::Create()
{
    return new RequestTargetMessage();
}

// From src/Messaging/0x0077B130_RequestTargetMessage_Clone.cpp
// FUNCTION: 0x0077B130
void *RequestTargetMessage::Clone()
{
    return new RequestTargetMessage(*this);
}

// From src/Messaging/0x0077B1A0_RequestTargetMessage_GetName.cpp
// FUNCTION: 0x0077B1A0
void *RequestTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"RequestTargetMessage");
    return &s_name;
}
