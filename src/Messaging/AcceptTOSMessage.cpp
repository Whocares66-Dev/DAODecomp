#include "AcceptTOSMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AcceptTOSMessage::s_classInfo = {-1, 0};
unsigned int AcceptTOSMessage::GetType::s_guard;

// From src/Messaging/0x006199C0_AcceptTOSMessage_Create.cpp
// FUNCTION: 0x006199C0
void *AcceptTOSMessage::Create()
{
    return new AcceptTOSMessage();
}

// From src/Messaging/0x0061A4D0_AcceptTOSMessage_GetType.cpp
// FUNCTION: 0x0061A4D0
void *AcceptTOSMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A500_AcceptTOSMessage_Clone.cpp
// FUNCTION: 0x0061A500
void *AcceptTOSMessage::Clone()
{
    return new AcceptTOSMessage(*this);
}

// From src/Messaging/0x0061A570_AcceptTOSMessage_InitType.cpp
// FUNCTION: 0x0061A570
void AcceptTOSMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A590_AcceptTOSMessage_GetName.cpp
// FUNCTION: 0x0061A590
void *AcceptTOSMessage::GetName()
{
    static ECBase::ECString s_name(L"AcceptTOSMessage");
    return &s_name;
}
