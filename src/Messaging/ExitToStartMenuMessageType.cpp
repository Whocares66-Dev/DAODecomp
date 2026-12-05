#include "PCH/GUIPCH.h"
#include "ExitToStartMenuMessage.h"

// From src/Messaging/0x00717BC0_ExitToStartMenuMessage_GetType.cpp
// FUNCTION: 0x00717BC0
void *ExitToStartMenuMessage::GetType()
{
    if ((ExitToStartMenuMessage::GetType::s_guard & 1) == 0)
    {
        ExitToStartMenuMessage::GetType::s_guard = ExitToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
