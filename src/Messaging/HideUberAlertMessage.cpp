#include "PCH/GUIPCH.h"
#include "HideUberAlertMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideUberAlertMessage::s_classInfo = {-1, 0};
unsigned int HideUberAlertMessage::GetType::s_guard;

// From src/Messaging/0x0062EF30_HideUberAlertMessage_GetType.cpp
// FUNCTION: 0x0062EF30
void *HideUberAlertMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0062EF60_HideUberAlertMessage_InitType.cpp
// FUNCTION: 0x0062EF60
void HideUberAlertMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0062F060_HideUberAlertMessage_Create.cpp
// FUNCTION: 0x0062F060
void *HideUberAlertMessage::Create()
{
    return new HideUberAlertMessage();
}

// From src/Messaging/0x0062F480_HideUberAlertMessage_Clone.cpp
// FUNCTION: 0x0062F480
void *HideUberAlertMessage::Clone()
{
    return new HideUberAlertMessage(*this);
}

// From src/Messaging/0x0062F4F0_HideUberAlertMessage_GetName.cpp
// FUNCTION: 0x0062F4F0
void *HideUberAlertMessage::GetName()
{
    static ECBase::ECString s_name(L"HideUberAlertMessage");
    return (void *)&s_name;
}
