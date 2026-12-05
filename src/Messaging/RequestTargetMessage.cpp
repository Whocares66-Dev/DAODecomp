#include "PCH/GUIPCH.h"
#include "RequestTargetMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo RequestTargetMessage::s_classInfo = {-1, 0};
unsigned int RequestTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772580_RequestTargetMessage_GetType.cpp
// FUNCTION: 0x00772580
void *RequestTargetMessage::GetType()
{
    if ((RequestTargetMessage::GetType::s_guard & 1) == 0)
    {
        RequestTargetMessage::GetType::s_guard = RequestTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007725C0_RequestTargetMessage_InitType.cpp
// FUNCTION: 0x007725C0
void RequestTargetMessage::InitType()
{
    if ((RequestTargetMessage::GetType::s_guard & 1) == 0)
    {
        RequestTargetMessage::GetType::s_guard = RequestTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0077B130_RequestTargetMessage_Clone.cpp
// FUNCTION: 0x0077B130
void *RequestTargetMessage::Clone()
{
    return new RequestTargetMessage(*this);
}

// From src/Messaging/0x0077B1A0_RequestTargetMessage_GetName.cpp
// FUNCTION: 0x0077B1A0
void *RequestTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"RequestTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RequestTargetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RequestTargetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RequestTargetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RequestTargetMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007738C0
void RequestTargetMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&targetType);
    input->ReadUInt32(&targetFlags);
}
