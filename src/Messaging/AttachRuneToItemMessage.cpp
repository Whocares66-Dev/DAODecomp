#include "PCH/GUIPCH.h"
#include "AttachRuneToItemMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo AttachRuneToItemMessage::s_classInfo = {-1, 0};
unsigned int AttachRuneToItemMessage::GetType::s_guard;

// From src/Messaging/0x00606260_AttachRuneToItemMessage_GetType.cpp
// FUNCTION: 0x00606260
void *AttachRuneToItemMessage::GetType()
{
    if ((AttachRuneToItemMessage::GetType::s_guard & 1) == 0)
    {
        AttachRuneToItemMessage::GetType::s_guard = AttachRuneToItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006062A0_AttachRuneToItemMessage_InitType.cpp
// FUNCTION: 0x006062A0
void AttachRuneToItemMessage::InitType()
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

// From src/Messaging/0x0060AAE0_AttachRuneToItemMessage_Clone.cpp
// FUNCTION: 0x0060AAE0
void *AttachRuneToItemMessage::Clone()
{
    return new AttachRuneToItemMessage(*this);
}

// From src/Messaging/0x0060AB50_AttachRuneToItemMessage_GetName.cpp
// FUNCTION: 0x0060AB50
void *AttachRuneToItemMessage::GetName()
{
    static ECBase::ECString s_name(L"AttachRuneToItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AttachRuneToItemMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AttachRuneToItemMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AttachRuneToItemMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AttachRuneToItemMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x007738C0
void AttachRuneToItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&runeItemId);
    input->ReadUInt32(&slotIndex);
}
