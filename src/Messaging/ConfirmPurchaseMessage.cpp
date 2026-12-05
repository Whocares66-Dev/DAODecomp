// The original translation unit of the object 0x00724630..0x00724850 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ConfirmPurchaseMessage.h"
#include "ECBase/ECString.h"

#include "CancelPurchaseMessage.h"

Messages::ClassInfo ConfirmPurchaseMessage::s_classInfo = {-1, 0};

unsigned int ConfirmPurchaseMessage::GetType::s_guard;

// From src/Messaging/0x00724630_ConfirmPurchaseMessage_Create.cpp
// FUNCTION: 0x00724630
ConfirmPurchaseMessage *ConfirmPurchaseMessage::Create()
{
    return new ConfirmPurchaseMessage();
}

// From src/Messaging/0x00724690_CancelPurchaseMessage_Create.cpp
// FUNCTION: 0x00724690
Messages::Message *CancelPurchaseMessage::Create()
{
    return new CancelPurchaseMessage();
}

// From src/Messaging/0x00724720_ConfirmPurchaseMessage_GetType.cpp
// FUNCTION: 0x00724720
void *ConfirmPurchaseMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00724750_ConfirmPurchaseMessage_Clone.cpp
// FUNCTION: 0x00724750
void *ConfirmPurchaseMessage::Clone()
{
    return new ConfirmPurchaseMessage(*this);
}

// From src/Messaging/0x007247C0_ConfirmPurchaseMessage_InitType.cpp
// FUNCTION: 0x007247C0
void ConfirmPurchaseMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007247E0_ConfirmPurchaseMessage_GetName.cpp
// FUNCTION: 0x007247E0
void *ConfirmPurchaseMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"ConfirmPurchaseMessage");
    return &s_name;
}
