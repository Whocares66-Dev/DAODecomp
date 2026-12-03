#include "CancelTOSMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CancelTOSMessage::s_classInfo = {-1, 0};
unsigned int CancelTOSMessage::GetType::s_guard;

// From src/Messaging/0x00619960_CancelTOSMessage_Create.cpp
// FUNCTION: 0x00619960
void *CancelTOSMessage::Create()
{
    return new CancelTOSMessage();
}

// From src/Messaging/0x0061A3A0_CancelTOSMessage_GetType.cpp
// FUNCTION: 0x0061A3A0
void *CancelTOSMessage::GetType()
{
    if ((CancelTOSMessage::GetType::s_guard & 1) == 0)
    {
        CancelTOSMessage::GetType::s_guard = CancelTOSMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A3D0_CancelTOSMessage_Clone.cpp
// FUNCTION: 0x0061A3D0
void *CancelTOSMessage::Clone()
{
    return new CancelTOSMessage(*this);
}

// From src/Messaging/0x0061A440_CancelTOSMessage_InitType.cpp
// FUNCTION: 0x0061A440
void CancelTOSMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A460_CancelTOSMessage_GetName.cpp
// FUNCTION: 0x0061A460
void *CancelTOSMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelTOSMessage");
    return &s_name;
}
