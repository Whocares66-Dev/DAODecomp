#include "CommitOptionsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CommitOptionsMessage::s_classInfo = {-1, 0};
unsigned int CommitOptionsMessage::GetType::s_guard;

// From src/Messaging/0x00413E50_CommitOptionsMessage_GetType.cpp
// FUNCTION: 0x00413E50
void *CommitOptionsMessage::GetType()
{
    if ((CommitOptionsMessage::GetType::s_guard & 1) == 0)
    {
        CommitOptionsMessage::GetType::s_guard = CommitOptionsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00413E90_CommitOptionsMessage_InitType.cpp
// FUNCTION: 0x00413E90
void CommitOptionsMessage::InitType()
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

// From src/Messaging/0x004141E0_CommitOptionsMessage_Clone.cpp
// FUNCTION: 0x004141E0
void *CommitOptionsMessage::Clone()
{
    return new CommitOptionsMessage(*this);
}

// From src/Messaging/0x00414250_CommitOptionsMessage_GetName.cpp
// FUNCTION: 0x00414250
void *CommitOptionsMessage::GetName()
{
    static ECBase::ECString s_name(L"CommitOptionsMessage");
    return &s_name;
}

// From src/Messaging/0x007792D0_CommitOptionsMessage_Create.cpp
// FUNCTION: 0x007792D0
void *CommitOptionsMessage::Create()
{
    return new CommitOptionsMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CommitOptionsMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CommitOptionsMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CommitOptionsMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CommitOptionsMessage::vf20(int,int,int,int)
{}
