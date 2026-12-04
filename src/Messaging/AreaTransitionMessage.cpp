#include "AreaTransitionMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo AreaTransitionMessage::s_classInfo = {-1, 0};
unsigned int AreaTransitionMessage::GetType::s_guard;

// From src/Messaging/0x00717D60_AreaTransitionMessage_AreaTransitionMessage.cpp
// FUNCTION: 0x00717D60
AreaTransitionMessage::AreaTransitionMessage()
{
    toPinIndex = 0;
}

// From src/Messaging/0x00717DC0_AreaTransitionMessage_GetType.cpp
// FUNCTION: 0x00717DC0
void *AreaTransitionMessage::GetType()
{
    if ((AreaTransitionMessage::GetType::s_guard & 1) == 0)
    {
        AreaTransitionMessage::GetType::s_guard = AreaTransitionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00717E00_AreaTransitionMessage_InitType.cpp
// FUNCTION: 0x00717E00
void AreaTransitionMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00717E60_AreaTransitionMessage_GetName.cpp
// FUNCTION: 0x00717E60
void *AreaTransitionMessage::GetName()
{
    static ECBase::ECString s_name(L"AreaTransitionMessage");
    return &s_name;
}

// From
// src/Messaging/0x00717ED0_AreaTransitionMessage_AreaTransitionMessage_constAreaTransitionMessage.cpp
// FUNCTION: 0x00717ED0
AreaTransitionMessage::AreaTransitionMessage(const AreaTransitionMessage &other)
    : Messages::GameMessage(other), fromAreaTag(other.fromAreaTag)
{
    toPinIndex = other.toPinIndex;
}

// From src/Messaging/0x007184F0_AreaTransitionMessage_Create.cpp
// FUNCTION: 0x007184F0
void *AreaTransitionMessage::Create()
{
    return new AreaTransitionMessage();
}

// From src/Messaging/0x00718560_AreaTransitionMessage_Clone.cpp
// FUNCTION: 0x00718560
void *AreaTransitionMessage::Clone()
{
    return new AreaTransitionMessage(*this);
}

// FUNCTION: 0x00775D50
void AreaTransitionMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadString(&fromAreaTag);
    input->ReadUInt32(&toPinIndex);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AreaTransitionMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AreaTransitionMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AreaTransitionMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AreaTransitionMessage::vf20(int, int, int, int)
{
}
