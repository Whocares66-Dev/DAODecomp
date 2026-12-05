#include "PCH/GUIPCH.h"
#include "SetSoundSetMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetSoundSetMessage::s_classInfo = {-1, 0};
unsigned int SetSoundSetMessage::GetType::s_guard;

// From src/Messaging/0x006063A0_SetSoundSetMessage_SetSoundSetMessage.cpp
// FUNCTION: 0x006063A0
SetSoundSetMessage::SetSoundSetMessage()
{
}

// From src/Messaging/0x00606400_SetSoundSetMessage_GetType.cpp
// FUNCTION: 0x00606400
void *SetSoundSetMessage::GetType()
{
    if ((SetSoundSetMessage::GetType::s_guard & 1) == 0)
    {
        SetSoundSetMessage::GetType::s_guard = SetSoundSetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606440_SetSoundSetMessage_InitType.cpp
// FUNCTION: 0x00606440
void SetSoundSetMessage::InitType()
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
    if (s_classInfo.id == -1 && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x006064A0_SetSoundSetMessage_SetSoundSetMessage_constSetSoundSetMessage.cpp
// FUNCTION: 0x006064A0
SetSoundSetMessage::SetSoundSetMessage(const SetSoundSetMessage &other) : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x0060ACA0_SetSoundSetMessage_Clone.cpp
// FUNCTION: 0x0060ACA0
void *SetSoundSetMessage::Clone()
{
    return new SetSoundSetMessage(*this);
}

// From src/Messaging/0x0060AD10_SetSoundSetMessage_GetName.cpp
// FUNCTION: 0x0060AD10
void *SetSoundSetMessage::GetName()
{
    static ECBase::ECString s_name(L"SetSoundSetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetSoundSetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetSoundSetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetSoundSetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetSoundSetMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void SetSoundSetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
