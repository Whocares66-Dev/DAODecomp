// The original translation unit of the object 0x00775330..0x0077F140 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "SkipMovieMessage.h"
#include "ECBase/ECString.h"
#include "ShutDownToStartMenuMessage.h"

Messages::ClassInfo SkipMovieMessage::s_classInfo = {-1, 0};

unsigned int SkipMovieMessage::GetType::s_guard;

// From src/Messaging/0x00775330_SkipMovieMessage_InitType.cpp
// FUNCTION: 0x00775330
void SkipMovieMessage::InitType()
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

// From src/Messaging/0x00775390_ShutDownToStartMenuMessage_InitType.cpp
// FUNCTION: 0x00775390
void ShutDownToStartMenuMessage::InitType()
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

// From src/Messaging/0x0077F060_SkipMovieMessage_Clone.cpp
// FUNCTION: 0x0077F060
void *SkipMovieMessage::Clone()
{
    return new SkipMovieMessage(*this);
}

// From src/Messaging/0x0077F0D0_SkipMovieMessage_GetName.cpp
// FUNCTION: 0x0077F0D0
void *SkipMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipMovieMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipMovieMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipMovieMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipMovieMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipMovieMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SkipMovieMessage::vf20(int, int, int, int)
{
}
