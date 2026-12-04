#include "CharGenSelectNameMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenSelectNameMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectNameMessage::GetType::s_guard;

// From src/Messaging/0x007351A0_CharGenSelectNameMessage_GetType.cpp
// FUNCTION: 0x007351A0
void *CharGenSelectNameMessage::GetType()
{
    if ((CharGenSelectNameMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectNameMessage::GetType::s_guard = CharGenSelectNameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007351E0_CharGenSelectNameMessage_InitType.cpp
// FUNCTION: 0x007351E0
void CharGenSelectNameMessage::InitType()
{
    if ((CharGenSelectNameMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectNameMessage::GetType::s_guard = CharGenSelectNameMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00735240_CharGenSelectNameMessage_GetName.cpp
// FUNCTION: 0x00735240
void *CharGenSelectNameMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectNameMessage");
    return &s_name;
}

// From src/Messaging/0x00735F00_CharGenSelectNameMessage_Create.cpp
// FUNCTION: 0x00735F00
void *CharGenSelectNameMessage::Create()
{
    return new CharGenSelectNameMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectNameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectNameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectNameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectNameMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void CharGenSelectNameMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&creatureId);
}
