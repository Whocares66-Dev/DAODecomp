#include "ShowCreditsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowCreditsMessage::s_classInfo = {-1, 0};
unsigned int ShowCreditsMessage::GetType::s_guard;

// From src/Messaging/0x0064CAB0_ShowCreditsMessage_GetType.cpp
// FUNCTION: 0x0064CAB0
void *ShowCreditsMessage::GetType()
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

// From src/Messaging/0x00774960_ShowCreditsMessage_InitType.cpp
// FUNCTION: 0x00774960
void ShowCreditsMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007787F0_ShowCreditsMessage_Create.cpp
// FUNCTION: 0x007787F0
void *ShowCreditsMessage::Create(void)
{
    return new ShowCreditsMessage();
}

// From src/Messaging/0x0077E340_ShowCreditsMessage_Clone.cpp
// FUNCTION: 0x0077E340
void *ShowCreditsMessage::Clone()
{
    return new ShowCreditsMessage(*this);
}

// From src/Messaging/0x0077E3B0_ShowCreditsMessage_GetName.cpp
// FUNCTION: 0x0077E3B0
void *ShowCreditsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowCreditsMessage");
    return &s_name;
}
