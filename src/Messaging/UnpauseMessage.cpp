#include "UnpauseMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UnpauseMessage::s_classInfo = {-1, 0};
unsigned int UnpauseMessage::GetType::s_guard;

// From src/Messaging/0x00774800_UnpauseMessage_GetType.cpp
// FUNCTION: 0x00774800
void *UnpauseMessage::GetType()
{
    if ((UnpauseMessage::GetType::s_guard & 1) == 0)
    {
        UnpauseMessage::GetType::s_guard = UnpauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774840_UnpauseMessage_InitType.cpp
// FUNCTION: 0x00774840
void UnpauseMessage::InitType()
{
    if ((UnpauseMessage::GetType::s_guard & 1) == 0)
    {
        UnpauseMessage::GetType::s_guard = UnpauseMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007786D0_UnpauseMessage_Create.cpp
// FUNCTION: 0x007786D0
void *UnpauseMessage::Create()
{
    return new UnpauseMessage();
}

// From src/Messaging/0x0077E0A0_UnpauseMessage_Clone.cpp
// FUNCTION: 0x0077E0A0
void *UnpauseMessage::Clone()
{
    return new UnpauseMessage(*this);
}

// From src/Messaging/0x0077E110_UnpauseMessage_GetName.cpp
// FUNCTION: 0x0077E110
void *UnpauseMessage::GetName()
{
    static ECBase::ECString s_name(L"UnpauseMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UnpauseMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnpauseMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnpauseMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UnpauseMessage::vf20(int,int,int,int)
{}
