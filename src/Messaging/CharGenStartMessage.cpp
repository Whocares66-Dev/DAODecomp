// The original translation unit of CharGenStartMessage (0x007FBF70..0x007FC010).

#include "PCH/GUIPCH.h"
#include "CharGenStartMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo CharGenStartMessage::s_classInfo = {-1, 0};

unsigned int CharGenStartMessage::GetType::s_guard;

// From src/Messaging/0x007FBF70_CharGenStartMessage_GetType.cpp
// FUNCTION: 0x007FBF70
void *CharGenStartMessage::GetType()
{
    if ((CharGenStartMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartMessage::GetType::s_guard = CharGenStartMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FBFB0_CharGenStartMessage_InitType.cpp
// FUNCTION: 0x007FBFB0
void CharGenStartMessage::InitType()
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

// the exe folds this body with 0x007738C0
void CharGenStartMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&isLevelUp);
}

// From src/Messaging/0x007FC010_CharGenStartMessage_GetName.cpp
// FUNCTION: 0x007FC010
void *CharGenStartMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenStartMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenStartMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenStartMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenStartMessage::vf20(int, int, int, int)
{
}
