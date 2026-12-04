#include "WorldMapPreTransitionMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo WorldMapPreTransitionMessage::s_classInfo = {-1, 0};
unsigned int WorldMapPreTransitionMessage::GetType::s_guard;

// From src/Messaging/0x006FFD40_WorldMapPreTransitionMessage_GetType.cpp
// FUNCTION: 0x006FFD40
void *WorldMapPreTransitionMessage::GetType()
{
    if ((WorldMapPreTransitionMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapPreTransitionMessage::GetType::s_guard = WorldMapPreTransitionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006FFD80_WorldMapPreTransitionMessage_InitType.cpp
// FUNCTION: 0x006FFD80
void WorldMapPreTransitionMessage::InitType()
{
    if ((WorldMapPreTransitionMessage::GetType::s_guard & 1) == 0)
    {
        WorldMapPreTransitionMessage::GetType::s_guard = WorldMapPreTransitionMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x006FFE80_WorldMapPreTransitionMessage_Create.cpp
// FUNCTION: 0x006FFE80
Messages::Message *WorldMapPreTransitionMessage::Create()
{
    return new WorldMapPreTransitionMessage();
}

// From src/Messaging/0x00700330_WorldMapPreTransitionMessage_Clone.cpp
// FUNCTION: 0x00700330
void *WorldMapPreTransitionMessage::Clone()
{
    return new WorldMapPreTransitionMessage(*this);
}

// From src/Messaging/0x007003A0_WorldMapPreTransitionMessage_GetName.cpp
// FUNCTION: 0x007003A0
void *WorldMapPreTransitionMessage::GetName()
{
    static ECBase::ECString s_name(L"WorldMapPreTransitionMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void WorldMapPreTransitionMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapPreTransitionMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void WorldMapPreTransitionMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void WorldMapPreTransitionMessage::vf20(int, int, int, int)
{
}
