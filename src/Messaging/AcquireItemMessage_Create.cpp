// The original translation unit of the object 0x00778870..0x007788F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AcquireItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x00778870_AcquireItemMessage_Create.cpp
// FUNCTION: 0x00778870
void *AcquireItemMessage::Create()
{
    return new AcquireItemMessage();
}
