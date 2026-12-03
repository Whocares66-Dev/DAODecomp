// The original translation unit of the object 0x00779020..0x00779080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "LeftThumbstickMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x00779020_LeftThumbstickMessage_Create.cpp
// FUNCTION: 0x00779020
Messages::Message *LeftThumbstickMessage::Create()
{
    return new LeftThumbstickMessage();
}
