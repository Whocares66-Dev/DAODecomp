// The original translation unit of the object 0x007228A0..0x00722AA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "AddInDetailsMessage.h"
#include "ECBase/ECString.h"

#include "AddInStatusMessage.h"

// From src/Messaging/0x007228A0_AddInDetailsMessage_AddInDetailsMessage.cpp
// FUNCTION: 0x007228A0
AddInDetailsMessage::AddInDetailsMessage()
{
}

// From
// src/Messaging/0x00722900_AddInDetailsMessage_AddInDetailsMessage_constAddInDetailsMessage.cpp
// FUNCTION: 0x00722900
AddInDetailsMessage::AddInDetailsMessage(const AddInDetailsMessage &other) : Messages::Message(other), name(other.name)
{
}

// From src/Messaging/0x007229D0_AddInStatusMessage_AddInStatusMessage.cpp
// FUNCTION: 0x007229D0
AddInStatusMessage::AddInStatusMessage()
{
}

// From
// src/Messaging/0x00722A30_AddInStatusMessage_AddInStatusMessage_constAddInStatusMessage.cpp
// FUNCTION: 0x00722A30
AddInStatusMessage::AddInStatusMessage(const AddInStatusMessage &other) : Messages::Message(other), name(other.name)
{
}
