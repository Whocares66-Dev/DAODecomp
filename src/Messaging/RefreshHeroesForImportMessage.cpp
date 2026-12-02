#include "RefreshHeroesForImportMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RefreshHeroesForImportMessage::s_classInfo = {-1, 0};
unsigned int RefreshHeroesForImportMessage::GetType::s_guard;

// From src/Messaging/0x006CB470_RefreshHeroesForImportMessage_GetType.cpp
// FUNCTION: 0x006CB470
void *RefreshHeroesForImportMessage::GetType()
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

// From src/Messaging/0x00773390_RefreshHeroesForImportMessage_InitType.cpp
// FUNCTION: 0x00773390
void RefreshHeroesForImportMessage::InitType()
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

// From src/Messaging/0x00777E60_RefreshHeroesForImportMessage_Create.cpp
// FUNCTION: 0x00777E60
void *RefreshHeroesForImportMessage::Create()
{
    return new RefreshHeroesForImportMessage();
}

// From src/Messaging/0x0077C3A0_RefreshHeroesForImportMessage_Clone.cpp
// FUNCTION: 0x0077C3A0
void *RefreshHeroesForImportMessage::Clone()
{
    return new RefreshHeroesForImportMessage(*this);
}

// From src/Messaging/0x0077C410_RefreshHeroesForImportMessage_GetName.cpp
// FUNCTION: 0x0077C410
void *RefreshHeroesForImportMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshHeroesForImportMessage");
    return &s_name;
}
