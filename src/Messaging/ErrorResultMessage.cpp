// The original translation unit of the object 0x006191A0..0x00619340 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ErrorResultMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

#include "SetForwardingIdMessage.h"
#include "Messages/DataStream.h"

// From src/Messaging/0x006191A0_ErrorResultMessage_ErrorResultMessage.cpp
// FUNCTION: 0x006191A0
ErrorResultMessage::ErrorResultMessage() : field_0x4(0)
{
}

// From
// src/Messaging/0x00619200_ErrorResultMessage_ErrorResultMessage_constErrorResultMessage.cpp
// FUNCTION: 0x00619200
ErrorResultMessage::ErrorResultMessage(const ErrorResultMessage &other)
    : Messages::Message(other), field_0x4(other.field_0x4), text(other.text)
{
}

// From
// src/Messaging/0x00619270_SetForwardingIdMessage_SetForwardingIdMessage.cpp
// FUNCTION: 0x00619270
SetForwardingIdMessage::SetForwardingIdMessage() : Messages::Message()
{
}

// From
// src/Messaging/0x006192D0_SetForwardingIdMessage_SetForwardingIdMessage_constSetForwardingIdMessage.cpp
// FUNCTION: 0x006192D0
SetForwardingIdMessage::SetForwardingIdMessage(const SetForwardingIdMessage &other)
    : Messages::Message(other), name(other.name)
{
}

// FUNCTION: 0x0061A920
void ErrorResultMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&field_0x4);
    input->ReadString(&text);
}
