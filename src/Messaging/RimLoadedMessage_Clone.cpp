// The original translation unit of the object 0x0077E420..0x0077E500 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include <new>

// From src/Messaging/0x0077E420_RimLoadedMessage_Clone.cpp
// FUNCTION: 0x0077E420
void *RimLoadedMessage::Clone()
{
    return new RimLoadedMessage(*this);
}

// From src/Messaging/0x0077E490_RimLoadedMessage_GetName.cpp
// FUNCTION: 0x0077E490
void *RimLoadedMessage::GetName()
{
    static ECBase::ECString s_name(L"RimLoadedMessage");
    return &s_name;
}
