// The original translation unit of the object 0x0061A860..0x0061A9C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ErrorResultMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo ErrorResultMessage::s_classInfo = {-1, 0};

unsigned int ErrorResultMessage::GetType::s_guard;

#include "SetForwardingIdMessage.h"
#include "Messages/DataStream.h"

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
