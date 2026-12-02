#include "UserTogglePauseMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UserTogglePauseMessage::s_classInfo = {-1, 0};
unsigned int UserTogglePauseMessage::GetType::s_guard;

// From src/Messaging/0x0063FE90_UserTogglePauseMessage_GetType.cpp
// FUNCTION: 0x0063FE90
void *UserTogglePauseMessage::GetType()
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

// From src/Messaging/0x007748A0_UserTogglePauseMessage_InitType.cpp
// FUNCTION: 0x007748A0
void UserTogglePauseMessage::InitType()
{
    if ((UserTogglePauseMessage::GetType::s_guard & 1) == 0)
    {
        UserTogglePauseMessage::GetType::s_guard = UserTogglePauseMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778730_UserTogglePauseMessage_Create.cpp
// FUNCTION: 0x00778730
void *UserTogglePauseMessage::Create()
{
    return new UserTogglePauseMessage();
}

// From src/Messaging/0x0077E180_UserTogglePauseMessage_Clone.cpp
// FUNCTION: 0x0077E180
void *UserTogglePauseMessage::Clone()
{
    return new UserTogglePauseMessage(*this);
}

// From src/Messaging/0x0077E1F0_UserTogglePauseMessage_GetName.cpp
// FUNCTION: 0x0077E1F0
void *UserTogglePauseMessage::GetName()
{
    static ECBase::ECString s_name(L"UserTogglePauseMessage");
    return &s_name;
}
