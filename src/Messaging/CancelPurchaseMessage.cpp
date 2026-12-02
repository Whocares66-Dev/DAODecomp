#include "CancelPurchaseMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CancelPurchaseMessage::s_classInfo = {-1, 0};
unsigned int CancelPurchaseMessage::GetType::s_guard;

// From src/Messaging/0x00724690_CancelPurchaseMessage_Create.cpp
// FUNCTION: 0x00724690
Messages::Message *CancelPurchaseMessage::Create()
{
    return new CancelPurchaseMessage();
}

// From src/Messaging/0x00724850_CancelPurchaseMessage_GetType.cpp
// FUNCTION: 0x00724850
void *CancelPurchaseMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00724880_CancelPurchaseMessage_Clone.cpp
// FUNCTION: 0x00724880
void *CancelPurchaseMessage::Clone()
{
    return new CancelPurchaseMessage(*this);
}

// From src/Messaging/0x007248F0_CancelPurchaseMessage_InitType.cpp
// FUNCTION: 0x007248F0
void CancelPurchaseMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00724910_CancelPurchaseMessage_GetName.cpp
// FUNCTION: 0x00724910
void *CancelPurchaseMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelPurchaseMessage");
    return &s_name;
}
