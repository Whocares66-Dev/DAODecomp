#include "SelectHeroMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectHeroMessage::s_classInfo = {-1, 0};
unsigned int SelectHeroMessage::GetType::s_guard;

// From src/Messaging/0x006CB4B0_SelectHeroMessage_GetType.cpp
// FUNCTION: 0x006CB4B0
void *SelectHeroMessage::GetType()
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

// From src/Messaging/0x007733F0_SelectHeroMessage_InitType.cpp
// FUNCTION: 0x007733F0
void SelectHeroMessage::InitType()
{
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0)
    {
        SelectHeroMessage::GetType::s_guard = SelectHeroMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00777EC0_SelectHeroMessage_Create.cpp
// FUNCTION: 0x00777EC0
void *SelectHeroMessage::Create(void)
{
    return new SelectHeroMessage();
}

// From src/Messaging/0x0077C480_SelectHeroMessage_Clone.cpp
// FUNCTION: 0x0077C480
void *SelectHeroMessage::Clone()
{
    return new SelectHeroMessage(*this);
}

// From src/Messaging/0x0077C4F0_SelectHeroMessage_GetName.cpp
// FUNCTION: 0x0077C4F0
void *SelectHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectHeroMessage");
    return &s_name;
}
