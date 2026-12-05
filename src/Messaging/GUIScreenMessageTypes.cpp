#include "PCH/GUIPCH.h"
#include "ToggleFullScreenGUIMessage.h"
#include "PopGUIScreenMessage.h"
#include "CycleFullScreenGUILeftMessage.h"

// From src/Messaging/0x00605F20_ToggleFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00605F20
void *ToggleFullScreenGUIMessage::GetType()
{
    if ((ToggleFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        ToggleFullScreenGUIMessage::GetType::s_guard = ToggleFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606000_PopGUIScreenMessage_GetType.cpp
// FUNCTION: 0x00606000
void *PopGUIScreenMessage::GetType()
{
    if ((PopGUIScreenMessage::GetType::s_guard & 1) == 0)
    {
        PopGUIScreenMessage::GetType::s_guard = PopGUIScreenMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606180_CycleFullScreenGUILeftMessage_GetType.cpp
// FUNCTION: 0x00606180
void *CycleFullScreenGUILeftMessage::GetType()
{
    if ((CycleFullScreenGUILeftMessage::GetType::s_guard & 1) == 0)
    {
        CycleFullScreenGUILeftMessage::GetType::s_guard = CycleFullScreenGUILeftMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
