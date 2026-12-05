#include "PCH/GUIPCH.h"
#include "DetachRuneFromItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DetachRuneFromItemMessage::s_classInfo = {-1, 0};
unsigned int DetachRuneFromItemMessage::GetType::s_guard;

// From src/Messaging/0x00606300_DetachRuneFromItemMessage_GetType.cpp
// FUNCTION: 0x00606300
void *DetachRuneFromItemMessage::GetType()
{
    if ((DetachRuneFromItemMessage::GetType::s_guard & 1) == 0)
    {
        DetachRuneFromItemMessage::GetType::s_guard = DetachRuneFromItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606340_DetachRuneFromItemMessage_InitType.cpp
// FUNCTION: 0x00606340
void DetachRuneFromItemMessage::InitType()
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

// From src/Messaging/0x0060ABC0_DetachRuneFromItemMessage_Clone.cpp
// FUNCTION: 0x0060ABC0
void *DetachRuneFromItemMessage::Clone()
{
    return new DetachRuneFromItemMessage(*this);
}

// From src/Messaging/0x0060AC30_DetachRuneFromItemMessage_GetName.cpp
// FUNCTION: 0x0060AC30
void *DetachRuneFromItemMessage::GetName()
{
    static ECBase::ECString s_name(L"DetachRuneFromItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DetachRuneFromItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DetachRuneFromItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DetachRuneFromItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DetachRuneFromItemMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void DetachRuneFromItemMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&slotIndex);
}
