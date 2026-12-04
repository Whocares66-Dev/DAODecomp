#include "SetActiveQuestMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetActiveQuestMessage::s_classInfo = {-1, 0};
unsigned int SetActiveQuestMessage::GetType::s_guard;

// From src/Messaging/0x006EAD00_SetActiveQuestMessage_SetActiveQuestMessage.cpp
// FUNCTION: 0x006EAD00
SetActiveQuestMessage::SetActiveQuestMessage()
{
}

// From src/Messaging/0x006EAD60_SetActiveQuestMessage_GetType.cpp
// FUNCTION: 0x006EAD60
void *SetActiveQuestMessage::GetType()
{
    if ((SetActiveQuestMessage::GetType::s_guard & 1) == 0)
    {
        SetActiveQuestMessage::GetType::s_guard = SetActiveQuestMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006EADA0_SetActiveQuestMessage_InitType.cpp
// FUNCTION: 0x006EADA0
void SetActiveQuestMessage::InitType()
{
    if ((SetActiveQuestMessage::GetType::s_guard & 1) == 0)
    {
        SetActiveQuestMessage::GetType::s_guard = SetActiveQuestMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x006EAE00_SetActiveQuestMessage_GetName.cpp
// FUNCTION: 0x006EAE00
void *SetActiveQuestMessage::GetName()
{
    static ECBase::ECString s_name(L"SetActiveQuestMessage");
    return &s_name;
}

// From
// src/Messaging/0x006EAE70_SetActiveQuestMessage_SetActiveQuestMessage_constSetActiveQuestMessage.cpp
// FUNCTION: 0x006EAE70
SetActiveQuestMessage::SetActiveQuestMessage(const SetActiveQuestMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x006EB320_SetActiveQuestMessage_Create.cpp
// FUNCTION: 0x006EB320
void *SetActiveQuestMessage::Create()
{
    return new SetActiveQuestMessage();
}

// From src/Messaging/0x006EB450_SetActiveQuestMessage_Clone.cpp
// FUNCTION: 0x006EB450
void *SetActiveQuestMessage::Clone()
{
    return new SetActiveQuestMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetActiveQuestMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SetActiveQuestMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetActiveQuestMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetActiveQuestMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetActiveQuestMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void SetActiveQuestMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
