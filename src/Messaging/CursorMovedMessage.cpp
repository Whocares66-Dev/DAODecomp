#include "CursorMovedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CursorMovedMessage::s_classInfo = {-1, 0};
unsigned int CursorMovedMessage::GetType::s_guard;

// From src/Messaging/0x007719A0_CursorMovedMessage_GetType.cpp
// FUNCTION: 0x007719A0
void *CursorMovedMessage::GetType()
{
    if ((CursorMovedMessage::GetType::s_guard & 1) == 0)
    {
        CursorMovedMessage::GetType::s_guard = CursorMovedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007719E0_CursorMovedMessage_InitType.cpp
// FUNCTION: 0x007719E0
void CursorMovedMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00776E00_CursorMovedMessage_Create.cpp
// FUNCTION: 0x00776E00
Messages::Message *CursorMovedMessage::Create()
{
    return new CursorMovedMessage();
}

// From src/Messaging/0x0077A090_CursorMovedMessage_Clone.cpp
// FUNCTION: 0x0077A090
void *CursorMovedMessage::Clone()
{
    return new CursorMovedMessage(*this);
}

// From src/Messaging/0x0077A100_CursorMovedMessage_GetName.cpp
// FUNCTION: 0x0077A100
void *CursorMovedMessage::GetName()
{
    static ECBase::ECString s_name(L"CursorMovedMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CursorMovedMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CursorMovedMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CursorMovedMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CursorMovedMessage::vf20(int,int,int,int)
{}
