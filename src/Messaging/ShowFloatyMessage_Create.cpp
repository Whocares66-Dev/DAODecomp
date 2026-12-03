// The original translation unit of the object 0x00778C60..0x00778CE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ShowFloatyMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x00778C60_ShowFloatyMessage_Create.cpp
// FUNCTION: 0x00778C60
Messages::GameMessage *ShowFloatyMessage::Create()
{
    return new ShowFloatyMessage();
}
