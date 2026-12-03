#include "MarkCodexAsReadMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo MarkCodexAsReadMessage::s_classInfo = {-1, 0};
unsigned int MarkCodexAsReadMessage::GetType::s_guard;

// From
// src/Messaging/0x00774550_MarkCodexAsReadMessage_MarkCodexAsReadMessage.cpp
// FUNCTION: 0x00774550
MarkCodexAsReadMessage::MarkCodexAsReadMessage()
{
}

// From src/Messaging/0x007745B0_MarkCodexAsReadMessage_GetType.cpp
// FUNCTION: 0x007745B0
void *MarkCodexAsReadMessage::GetType()
{
    if ((MarkCodexAsReadMessage::GetType::s_guard & 1) == 0)
    {
        MarkCodexAsReadMessage::GetType::s_guard = MarkCodexAsReadMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007745F0_MarkCodexAsReadMessage_InitType.cpp
// FUNCTION: 0x007745F0
void MarkCodexAsReadMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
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

// From
// src/Messaging/0x00774650_MarkCodexAsReadMessage_MarkCodexAsReadMessage_constMarkCodexAsReadMessage.cpp
// FUNCTION: 0x00774650
MarkCodexAsReadMessage::MarkCodexAsReadMessage(const MarkCodexAsReadMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x00776A70_MarkCodexAsReadMessage_Create.cpp
// FUNCTION: 0x00776A70
void *MarkCodexAsReadMessage::Create()
{
    return new MarkCodexAsReadMessage();
}

// From src/Messaging/0x0077DE00_MarkCodexAsReadMessage_Clone.cpp
// FUNCTION: 0x0077DE00
void *MarkCodexAsReadMessage::Clone()
{
    return new MarkCodexAsReadMessage(*this);
}

// From src/Messaging/0x0077DE70_MarkCodexAsReadMessage_GetName.cpp
// FUNCTION: 0x0077DE70
void *MarkCodexAsReadMessage::GetName()
{
    static ECBase::ECString s_name(L"MarkCodexAsReadMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void MarkCodexAsReadMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void MarkCodexAsReadMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MarkCodexAsReadMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MarkCodexAsReadMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void MarkCodexAsReadMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void MarkCodexAsReadMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
