#include "PCH/GUIPCH.h"
#include "ShowBookFrontMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowBookFrontMessage::s_classInfo = {-1, 0};
unsigned int ShowBookFrontMessage::GetType::s_guard;

// From src/Messaging/0x00716D00_ShowBookFrontMessage_GetType.cpp
// FUNCTION: 0x00716D00
void *ShowBookFrontMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00716D30_ShowBookFrontMessage_Clone.cpp
// FUNCTION: 0x00716D30
void *ShowBookFrontMessage::Clone()
{
    return new ShowBookFrontMessage(*this);
}

// From src/Messaging/0x00716DA0_ShowBookFrontMessage_InitType.cpp
// FUNCTION: 0x00716DA0
void ShowBookFrontMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00716DC0_ShowBookFrontMessage_GetName.cpp
// FUNCTION: 0x00716DC0
void *ShowBookFrontMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowBookFrontMessage");
    return &s_name;
}
