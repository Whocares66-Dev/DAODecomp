#include "PauseMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PauseMessage::s_classInfo = {-1, 0};
unsigned int PauseMessage::GetType::s_guard;

// From src/Messaging/0x00774760_PauseMessage_GetType.cpp
// FUNCTION: 0x00774760
void *PauseMessage::GetType()
{
    if ((PauseMessage::GetType::s_guard & 1) == 0)
    {
        PauseMessage::GetType::s_guard = PauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007747A0_PauseMessage_InitType.cpp
// FUNCTION: 0x007747A0
void PauseMessage::InitType()
{
    if ((PauseMessage::GetType::s_guard & 1) == 0)
    {
        PauseMessage::GetType::s_guard = PauseMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778670_PauseMessage_Create.cpp
// FUNCTION: 0x00778670
void *PauseMessage::Create()
{
    return new PauseMessage();
}

// From src/Messaging/0x0077DFC0_PauseMessage_Clone.cpp
// FUNCTION: 0x0077DFC0
void *PauseMessage::Clone()
{
    return new PauseMessage(*this);
}

// From src/Messaging/0x0077E030_PauseMessage_GetName.cpp
// FUNCTION: 0x0077E030
void *PauseMessage::GetName()
{
    static ECBase::ECString s_name(L"PauseMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PauseMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PauseMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PauseMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PauseMessage::vf20(int,int,int,int)
{}
