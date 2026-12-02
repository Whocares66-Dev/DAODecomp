// The original translation unit of the object 0x00724630..0x00724720 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ConfirmPurchaseMessage.h"
#include "ECBase/ECString.h"

#include "CancelPurchaseMessage.h"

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
