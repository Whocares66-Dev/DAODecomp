#include "RightThumbstickMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RightThumbstickMessage::s_classInfo = {-1, 0};
unsigned int RightThumbstickMessage::GetType::s_guard;

// From src/Messaging/0x00775490_RightThumbstickMessage_GetType.cpp
// FUNCTION: 0x00775490
void *RightThumbstickMessage::GetType()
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

// From src/Messaging/0x007754D0_RightThumbstickMessage_InitType.cpp
// FUNCTION: 0x007754D0
void RightThumbstickMessage::InitType()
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

// From src/Messaging/0x00779080_RightThumbstickMessage_Create.cpp
// FUNCTION: 0x00779080
Messages::Message *RightThumbstickMessage::Create()
{
    return new RightThumbstickMessage();
}

// From src/Messaging/0x0077F300_RightThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F300
void *RightThumbstickMessage::Clone()
{
    return new RightThumbstickMessage(*this);
}

// From src/Messaging/0x0077F370_RightThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F370
void *RightThumbstickMessage::GetName()
{
    static ECBase::ECString s_name(L"RightThumbstickMessage");
    return &s_name;
}
