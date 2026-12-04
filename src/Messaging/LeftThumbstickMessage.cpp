// The original translation unit of the object 0x007753F0..0x00775530 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "LeftThumbstickMessage.h"
#include "ECBase/ECString.h"

#include "RightThumbstickMessage.h"

// From src/Messaging/0x007753F0_LeftThumbstickMessage_GetType.cpp
// FUNCTION: 0x007753F0
void *LeftThumbstickMessage::GetType()
{
    if ((LeftThumbstickMessage::GetType::s_guard & 1) == 0)
    {
        LeftThumbstickMessage::GetType::s_guard = LeftThumbstickMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775430_LeftThumbstickMessage_InitType.cpp
// FUNCTION: 0x00775430
void LeftThumbstickMessage::InitType()
{
    if ((LeftThumbstickMessage::GetType::s_guard & 1) == 0)
    {
        LeftThumbstickMessage::GetType::s_guard = LeftThumbstickMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00775490_RightThumbstickMessage_GetType.cpp
// FUNCTION: 0x00775490
void *RightThumbstickMessage::GetType()
{
    if ((RightThumbstickMessage::GetType::s_guard & 1) == 0)
    {
        RightThumbstickMessage::GetType::s_guard = RightThumbstickMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007754D0_RightThumbstickMessage_InitType.cpp
// FUNCTION: 0x007754D0
void RightThumbstickMessage::InitType()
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void LeftThumbstickMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LeftThumbstickMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LeftThumbstickMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void LeftThumbstickMessage::vf20(int, int, int, int)
{
}
