#include "CancelAccountCreationMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CancelAccountCreationMessage::s_classInfo = {-1, 0};
unsigned int CancelAccountCreationMessage::GetType::s_guard;

// From src/Messaging/0x006198A0_CancelAccountCreationMessage_Create.cpp
// FUNCTION: 0x006198A0
void *CancelAccountCreationMessage::Create()
{
    return new CancelAccountCreationMessage();
}

// From src/Messaging/0x0061A140_CancelAccountCreationMessage_GetType.cpp
// FUNCTION: 0x0061A140
void *CancelAccountCreationMessage::GetType()
{
    if ((CancelAccountCreationMessage::GetType::s_guard & 1) == 0)
    {
        CancelAccountCreationMessage::GetType::s_guard = CancelAccountCreationMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A170_CancelAccountCreationMessage_Clone.cpp
// FUNCTION: 0x0061A170
void *CancelAccountCreationMessage::Clone()
{
    return new CancelAccountCreationMessage(*this);
}

// From src/Messaging/0x0061A1E0_CancelAccountCreationMessage_InitType.cpp
// FUNCTION: 0x0061A1E0
void CancelAccountCreationMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A200_CancelAccountCreationMessage_GetName.cpp
// FUNCTION: 0x0061A200
void *CancelAccountCreationMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelAccountCreationMessage");
    return &s_name;
}
