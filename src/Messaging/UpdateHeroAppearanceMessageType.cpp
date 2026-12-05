#include "PCH/GUIPCH.h"
#include "UpdateHeroAppearanceMessage.h"
#include "ImportHeroMessage.h"

// From src/Messaging/0x007343E0_UpdateHeroAppearanceMessage_GetType.cpp
// FUNCTION: 0x007343E0
void *UpdateHeroAppearanceMessage::GetType()
{
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0)
    {
        UpdateHeroAppearanceMessage::GetType::s_guard = UpdateHeroAppearanceMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734420_ImportHeroMessage_GetType.cpp
// FUNCTION: 0x00734420
void *ImportHeroMessage::GetType()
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
    return &s_classInfo;
}
