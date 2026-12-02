// The original translation unit of the object 0x00725B30..0x00725C10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CountIngredientsMessage.h"
#include "ECBase/ECString.h"

#include "CraftItemMessage.h"
#include "Messages/DataStream.h"

// From src/Messaging/0x00725B30_CountIngredientsMessage_Create.cpp
// FUNCTION: 0x00725B30
void *CountIngredientsMessage::Create()
{
    return new CountIngredientsMessage();
}

// From src/Messaging/0x00725B90_CraftItemMessage_Create.cpp
// FUNCTION: 0x00725B90
void *CraftItemMessage::Create()
{
    return new CraftItemMessage();
}
