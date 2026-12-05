#include "PCH/GUIPCH.h"
#include "SelectPartyMemberUnderCursorMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo SelectPartyMemberUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int SelectPartyMemberUnderCursorMessage::GetType::s_guard;

// From src/Messaging/0x00773F90_SelectPartyMemberUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00773F90
void *SelectPartyMemberUnderCursorMessage::GetType()
{
    if ((SelectPartyMemberUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        SelectPartyMemberUnderCursorMessage::GetType::s_guard =
            SelectPartyMemberUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00773FD0_SelectPartyMemberUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00773FD0
void SelectPartyMemberUnderCursorMessage::InitType()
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

// From src/Messaging/0x0077D620_SelectPartyMemberUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D620
void *SelectPartyMemberUnderCursorMessage::Clone()
{
    return new SelectPartyMemberUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D690_SelectPartyMemberUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D690
void *SelectPartyMemberUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPartyMemberUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPartyMemberUnderCursorMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPartyMemberUnderCursorMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPartyMemberUnderCursorMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPartyMemberUnderCursorMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00774030
void SelectPartyMemberUnderCursorMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(&flag4);
}
