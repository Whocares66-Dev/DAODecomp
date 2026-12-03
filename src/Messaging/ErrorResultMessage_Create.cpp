// The original translation unit of the object 0x00619670..0x006196E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ErrorResultMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

// From src/Messaging/0x00619670_ErrorResultMessage_Create.cpp
// FUNCTION: 0x00619670
void *ErrorResultMessage::Create()
{
    return new ErrorResultMessage();
}
