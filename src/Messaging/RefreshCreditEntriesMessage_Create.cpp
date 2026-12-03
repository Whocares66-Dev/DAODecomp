// The original translation unit of the object 0x00778790..0x007787F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RefreshCreditEntriesMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x00778790_RefreshCreditEntriesMessage_Create.cpp
// FUNCTION: 0x00778790
Messages::Message *RefreshCreditEntriesMessage::Create()
{
    return new RefreshCreditEntriesMessage();
}
