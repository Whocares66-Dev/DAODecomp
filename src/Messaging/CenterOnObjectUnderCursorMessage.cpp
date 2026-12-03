#include "CenterOnObjectUnderCursorMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CenterOnObjectUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int CenterOnObjectUnderCursorMessage::GetType::s_guard;

// From src/Messaging/0x007740F0_CenterOnObjectUnderCursorMessage_GetType.cpp
// FUNCTION: 0x007740F0
void *CenterOnObjectUnderCursorMessage::GetType()
{
    if ((CenterOnObjectUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        CenterOnObjectUnderCursorMessage::GetType::s_guard = CenterOnObjectUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774130_CenterOnObjectUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774130
void CenterOnObjectUnderCursorMessage::InitType()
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

// From src/Messaging/0x00776670_CenterOnObjectUnderCursorMessage_Create.cpp
// FUNCTION: 0x00776670
Messages::Message *CenterOnObjectUnderCursorMessage::Create()
{
    return new CenterOnObjectUnderCursorMessage();
}

// From src/Messaging/0x0077D7E0_CenterOnObjectUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D7E0
void *CenterOnObjectUnderCursorMessage::Clone()
{
    return new CenterOnObjectUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D850_CenterOnObjectUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D850
void *CenterOnObjectUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"CenterOnObjectUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CenterOnObjectUnderCursorMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnObjectUnderCursorMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CenterOnObjectUnderCursorMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CenterOnObjectUnderCursorMessage::vf20(int,int,int,int)
{}
