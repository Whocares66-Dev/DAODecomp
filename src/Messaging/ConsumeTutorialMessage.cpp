#include "PCH/GUIPCH.h"
#include "ConsumeTutorialMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo ConsumeTutorialMessage::s_classInfo = {-1, 0};
unsigned int ConsumeTutorialMessage::GetType::s_guard;

// From src/Messaging/0x00772FB0_ConsumeTutorialMessage_GetType.cpp
// FUNCTION: 0x00772FB0
void *ConsumeTutorialMessage::GetType()
{
    if ((ConsumeTutorialMessage::GetType::s_guard & 1) == 0)
    {
        ConsumeTutorialMessage::GetType::s_guard = ConsumeTutorialMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772FF0_ConsumeTutorialMessage_InitType.cpp
// FUNCTION: 0x00772FF0
void ConsumeTutorialMessage::InitType()
{
    if ((ConsumeTutorialMessage::GetType::s_guard & 1) == 0)
    {
        ConsumeTutorialMessage::GetType::s_guard = ConsumeTutorialMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077BD80_ConsumeTutorialMessage_Clone.cpp
// FUNCTION: 0x0077BD80
void *ConsumeTutorialMessage::Clone()
{
    return new ConsumeTutorialMessage(*this);
}

// From src/Messaging/0x0077BDF0_ConsumeTutorialMessage_GetName.cpp
// FUNCTION: 0x0077BDF0
void *ConsumeTutorialMessage::GetName()
{
    static ECBase::ECString s_name(L"ConsumeTutorialMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ConsumeTutorialMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ConsumeTutorialMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ConsumeTutorialMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ConsumeTutorialMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00774030
void ConsumeTutorialMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&flag4);
}
