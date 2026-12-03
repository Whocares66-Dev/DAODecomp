// The original translation unit of the object 0x00722C10..0x00722C80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AddInDetailsMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x00722C10_AddInDetailsMessage_Create.cpp
// FUNCTION: 0x00722C10
void *AddInDetailsMessage::Create()
{
    return new AddInDetailsMessage();
}
