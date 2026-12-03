#include "ExitToStartMenuMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ExitToStartMenuMessage::s_classInfo = {-1, 0};
unsigned int ExitToStartMenuMessage::GetType::s_guard;

// From src/Messaging/0x00717BC0_ExitToStartMenuMessage_GetType.cpp
// FUNCTION: 0x00717BC0
void *ExitToStartMenuMessage::GetType()
{
    if ((ExitToStartMenuMessage::GetType::s_guard & 1) == 0)
    {
        ExitToStartMenuMessage::GetType::s_guard = ExitToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775670_ExitToStartMenuMessage_InitType.cpp
// FUNCTION: 0x00775670
void ExitToStartMenuMessage::InitType()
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

// From src/Messaging/0x007791A0_ExitToStartMenuMessage_Create.cpp
// FUNCTION: 0x007791A0
void *ExitToStartMenuMessage::Create()
{
    return new ExitToStartMenuMessage();
}

// From src/Messaging/0x0077F5A0_ExitToStartMenuMessage_Clone.cpp
// FUNCTION: 0x0077F5A0
void *ExitToStartMenuMessage::Clone()
{
    return new ExitToStartMenuMessage(*this);
}

// From src/Messaging/0x0077F610_ExitToStartMenuMessage_GetName.cpp
// FUNCTION: 0x0077F610
void *ExitToStartMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"ExitToStartMenuMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ExitToStartMenuMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ExitToStartMenuMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ExitToStartMenuMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ExitToStartMenuMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ExitToStartMenuMessage::vf20(int,int,int,int)
{}
