#include "CharGenStartMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenStartMessage::s_classInfo = {-1, 0};
unsigned int CharGenStartMessage::GetType::s_guard;

// From src/Messaging/0x007FBF70_CharGenStartMessage_GetType.cpp
// FUNCTION: 0x007FBF70
void *CharGenStartMessage::GetType()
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

// From src/Messaging/0x007FBFB0_CharGenStartMessage_InitType.cpp
// FUNCTION: 0x007FBFB0
void CharGenStartMessage::InitType()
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

// From src/Messaging/0x007FC010_CharGenStartMessage_GetName.cpp
// FUNCTION: 0x007FC010
void *CharGenStartMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenStartMessage");
    return &s_name;
}

// From src/Messaging/0x007FC550_CharGenStartMessage_Create.cpp
// FUNCTION: 0x007FC550
void *CharGenStartMessage::Create()
{
    CharGenStartMessage *result = 0;
    CharGenStartMessage *p = new CharGenStartMessage();
    result = p;
    return result;
}

// From src/Messaging/0x007FC830_CharGenStartMessage_Clone.cpp
// FUNCTION: 0x007FC830
void *CharGenStartMessage::Clone()
{
    return new CharGenStartMessage(*this);
}
