// The original translation unit of the object 0x006191A0..0x0061A9C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ErrorResultMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

#include "SetForwardingIdMessage.h"
#include "Messages/DataStream.h"

Messages::ClassInfo ErrorResultMessage::s_classInfo = {-1, 0};

unsigned int ErrorResultMessage::GetType::s_guard;

// From src/Messaging/0x006191A0_ErrorResultMessage_ErrorResultMessage.cpp
// FUNCTION: 0x006191A0
ErrorResultMessage::ErrorResultMessage() : errorCode(0)
{
}

// From
// src/Messaging/0x00619200_ErrorResultMessage_ErrorResultMessage_constErrorResultMessage.cpp
// FUNCTION: 0x00619200
ErrorResultMessage::ErrorResultMessage(const ErrorResultMessage &other)
    : Messages::Message(other), errorCode(other.errorCode), text(other.text)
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

// From src/Messaging/0x0061A860_ErrorResultMessage_GetType.cpp
// FUNCTION: 0x0061A860
void *ErrorResultMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A890_ErrorResultMessage_Clone.cpp
// FUNCTION: 0x0061A890
void *ErrorResultMessage::Clone()
{
    return new ErrorResultMessage(*this);
}

// From src/Messaging/0x0061A900_ErrorResultMessage_InitType.cpp
// FUNCTION: 0x0061A900
void ErrorResultMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x0061A920
void ErrorResultMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&errorCode);
    input->ReadString(&text);
}

// From src/Messaging/0x0061A950_ErrorResultMessage_GetName.cpp
// FUNCTION: 0x0061A950
void *ErrorResultMessage::GetName()
{
    static ECBase::ECString s_name(L"ErrorResultMessage");
    return &s_name;
}
