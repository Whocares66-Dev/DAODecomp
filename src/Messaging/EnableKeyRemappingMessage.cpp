#include "PCH/GUIPCH.h"
#include "EnableKeyRemappingMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"
#include "Messages/DataStream.h"

Messages::ClassInfo EnableKeyRemappingMessage::s_classInfo = {-1, 0};
unsigned int EnableKeyRemappingMessage::GetType::s_guard;

// From
// src/Messaging/0x00775C50_EnableKeyRemappingMessage_EnableKeyRemappingMessage.cpp
// FUNCTION: 0x00775C50
EnableKeyRemappingMessage::EnableKeyRemappingMessage()
{
    bindingSlot = 0;
}

// From src/Messaging/0x00775CB0_EnableKeyRemappingMessage_GetType.cpp
// FUNCTION: 0x00775CB0
void *EnableKeyRemappingMessage::GetType()
{
    if ((EnableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        EnableKeyRemappingMessage::GetType::s_guard = EnableKeyRemappingMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775CF0_EnableKeyRemappingMessage_InitType.cpp
// FUNCTION: 0x00775CF0
void EnableKeyRemappingMessage::InitType()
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
    if ((int)s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x00775D80_EnableKeyRemappingMessage_EnableKeyRemappingMessage_constEnableKeyRemappingMessa.cpp
// FUNCTION: 0x00775D80
EnableKeyRemappingMessage::EnableKeyRemappingMessage(const EnableKeyRemappingMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
    bindingSlot = other.bindingSlot;
}

// From src/Messaging/0x0077FCC0_EnableKeyRemappingMessage_Clone.cpp
// FUNCTION: 0x0077FCC0
void *EnableKeyRemappingMessage::Clone()
{
    return new EnableKeyRemappingMessage(*this);
}

// From src/Messaging/0x0077FD30_EnableKeyRemappingMessage_GetName.cpp
// FUNCTION: 0x0077FD30
void *EnableKeyRemappingMessage::GetName()
{
    static ECBase::ECString s_name(L"EnableKeyRemappingMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void EnableKeyRemappingMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EnableKeyRemappingMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void EnableKeyRemappingMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void EnableKeyRemappingMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00775D50
void EnableKeyRemappingMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadString(&name);
    input->ReadUInt32(&bindingSlot);
}
