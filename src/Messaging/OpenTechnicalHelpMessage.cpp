#include "PCH/GUIPCH.h"
#include "OpenTechnicalHelpMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo OpenTechnicalHelpMessage::s_classInfo = {-1, 0};
unsigned int OpenTechnicalHelpMessage::GetType::s_guard;

// From src/Messaging/0x004B2540_OpenTechnicalHelpMessage_GetType.cpp
// FUNCTION: 0x004B2540
void *OpenTechnicalHelpMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004B2570_OpenTechnicalHelpMessage_InitType.cpp
// FUNCTION: 0x004B2570
void OpenTechnicalHelpMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}
