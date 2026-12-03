#include "ResumeGameMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ResumeGameMessage::s_classInfo = {-1, 0};
unsigned int ResumeGameMessage::GetType::s_guard;

// From src/Messaging/0x005D42E0_ResumeGameMessage_GetType.cpp
// FUNCTION: 0x005D42E0
void *ResumeGameMessage::GetType()
{
    if ((ResumeGameMessage::GetType::s_guard & 1) == 0)
    {
        ResumeGameMessage::GetType::s_guard = ResumeGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005D4320_ResumeGameMessage_InitType.cpp
// FUNCTION: 0x005D4320
void ResumeGameMessage::InitType()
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

// From src/Messaging/0x005D4DD0_ResumeGameMessage_Clone.cpp
// FUNCTION: 0x005D4DD0
void *ResumeGameMessage::Clone()
{
    return new ResumeGameMessage(*this);
}

// From src/Messaging/0x005D4E40_ResumeGameMessage_GetName.cpp
// FUNCTION: 0x005D4E40
void *ResumeGameMessage::GetName()
{
    static ECBase::ECString s_name(L"ResumeGameMessage");
    return &s_name;
}

// From src/Messaging/0x00777C50_ResumeGameMessage_Create.cpp
// FUNCTION: 0x00777C50
void *ResumeGameMessage::Create()
{
    return new ResumeGameMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ResumeGameMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ResumeGameMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ResumeGameMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ResumeGameMessage::vf20(int,int,int,int)
{}
