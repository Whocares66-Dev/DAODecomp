#include "ErrorResultMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo ErrorResultMessage::s_classInfo = {-1, 0};
unsigned int ErrorResultMessage::GetType::s_guard;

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

// From src/Messaging/0x00619670_ErrorResultMessage_Create.cpp
// FUNCTION: 0x00619670
void *ErrorResultMessage::Create()
{
    return new ErrorResultMessage();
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

// From src/Messaging/0x0061A950_ErrorResultMessage_GetName.cpp
// FUNCTION: 0x0061A950
void *ErrorResultMessage::GetName()
{
    static ECBase::ECString s_name(L"ErrorResultMessage");
    return &s_name;
}
