// The original translation unit of the object 0x007EAF60..0x007EB0C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "BuyItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

#include "SellItemMessage.h"

#include "CloseStoreMessage.h"

// From src/Messaging/0x007EAF60_BuyItemMessage_Create.cpp
// FUNCTION: 0x007EAF60
void *BuyItemMessage::Create()
{
    return new BuyItemMessage();
}

// From src/Messaging/0x007EAFE0_SellItemMessage_Create.cpp
// FUNCTION: 0x007EAFE0
void *SellItemMessage::Create()
{
    return new SellItemMessage();
}

// From src/Messaging/0x007EB060_CloseStoreMessage_Create.cpp
// FUNCTION: 0x007EB060
void *CloseStoreMessage::Create()
{
    return new CloseStoreMessage();
}
