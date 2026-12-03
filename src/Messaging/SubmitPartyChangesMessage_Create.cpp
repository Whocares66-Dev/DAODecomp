// The original translation unit of the object 0x00779770..0x007797D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SubmitPartyChangesMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x00779770_SubmitPartyChangesMessage_Create.cpp
// FUNCTION: 0x00779770
Messages::Message *SubmitPartyChangesMessage::Create()
{
    return new SubmitPartyChangesMessage();
}
