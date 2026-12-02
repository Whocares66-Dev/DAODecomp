#include "RefreshHeroesMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RefreshHeroesMessage::s_classInfo = {-1, 0};
unsigned int RefreshHeroesMessage::GetType::s_guard;

// From src/Messaging/0x006CB430_RefreshHeroesMessage_GetType.cpp
// FUNCTION: 0x006CB430
void *RefreshHeroesMessage::GetType()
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

// From src/Messaging/0x00773330_RefreshHeroesMessage_InitType.cpp
// FUNCTION: 0x00773330
void RefreshHeroesMessage::InitType()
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

// From src/Messaging/0x00777E00_RefreshHeroesMessage_Create.cpp
// FUNCTION: 0x00777E00
Messages::Message *RefreshHeroesMessage::Create()
{
    return new RefreshHeroesMessage();
}

// From src/Messaging/0x0077C2C0_RefreshHeroesMessage_Clone.cpp
// FUNCTION: 0x0077C2C0
void *RefreshHeroesMessage::Clone()
{
    return new RefreshHeroesMessage(*this);
}

// From src/Messaging/0x0077C330_RefreshHeroesMessage_GetName.cpp
// FUNCTION: 0x0077C330
void *RefreshHeroesMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshHeroesMessage");
    return &s_name;
}
