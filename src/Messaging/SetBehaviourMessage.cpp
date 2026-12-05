#include "PCH/GUIPCH.h"
#include "SetBehaviourMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetBehaviourMessage::s_classInfo = {-1, 0};
unsigned int SetBehaviourMessage::GetType::s_guard;

// From src/Messaging/0x007AC200_SetBehaviourMessage_GetType.cpp
// FUNCTION: 0x007AC200
void *SetBehaviourMessage::GetType()
{
    if ((SetBehaviourMessage::GetType::s_guard & 1) == 0)
    {
        SetBehaviourMessage::GetType::s_guard = SetBehaviourMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC240_SetBehaviourMessage_InitType.cpp
// FUNCTION: 0x007AC240
void SetBehaviourMessage::InitType()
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

// From src/Messaging/0x007ACA00_SetBehaviourMessage_Clone.cpp
// FUNCTION: 0x007ACA00
void *SetBehaviourMessage::Clone()
{
    return new SetBehaviourMessage(*this);
}

// From src/Messaging/0x007ACA70_SetBehaviourMessage_GetName.cpp
// FUNCTION: 0x007ACA70
void *SetBehaviourMessage::GetName()
{
    static ECBase::ECString s_name(L"SetBehaviourMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetBehaviourMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SetBehaviourMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetBehaviourMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetBehaviourMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetBehaviourMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SetBehaviourMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&behaviour);
}
