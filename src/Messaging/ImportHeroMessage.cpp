#include "ImportHeroMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ImportHeroMessage::s_classInfo = {-1, 0};
unsigned int ImportHeroMessage::GetType::s_guard;

// From src/Messaging/0x00734420_ImportHeroMessage_GetType.cpp
// FUNCTION: 0x00734420
void *ImportHeroMessage::GetType()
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

// From src/Messaging/0x00773590_ImportHeroMessage_InitType.cpp
// FUNCTION: 0x00773590
void ImportHeroMessage::InitType()
{
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0)
    {
        ImportHeroMessage::GetType::s_guard = ImportHeroMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778040_ImportHeroMessage_Create.cpp
// FUNCTION: 0x00778040
void *ImportHeroMessage::Create()
{
    return new ImportHeroMessage();
}

// From src/Messaging/0x0077C730_ImportHeroMessage_Clone.cpp
// FUNCTION: 0x0077C730
void *ImportHeroMessage::Clone()
{
    return new ImportHeroMessage(*this);
}

// From src/Messaging/0x0077C7A0_ImportHeroMessage_GetName.cpp
// FUNCTION: 0x0077C7A0
void *ImportHeroMessage::GetName()
{
    static ECBase::ECString s_name(L"ImportHeroMessage");
    return &s_name;
}
