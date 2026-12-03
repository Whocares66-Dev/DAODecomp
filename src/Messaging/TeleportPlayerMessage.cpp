#include "TeleportPlayerMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo TeleportPlayerMessage::s_classInfo = {-1, 0};
unsigned int TeleportPlayerMessage::GetType::s_guard;

// From src/Messaging/0x00775530_TeleportPlayerMessage_GetType.cpp
// FUNCTION: 0x00775530
void *TeleportPlayerMessage::GetType()
{
    if ((TeleportPlayerMessage::GetType::s_guard & 1) == 0)
    {
        TeleportPlayerMessage::GetType::s_guard = TeleportPlayerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775570_TeleportPlayerMessage_InitType.cpp
// FUNCTION: 0x00775570
void TeleportPlayerMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x007790E0_TeleportPlayerMessage_Create.cpp
// FUNCTION: 0x007790E0
void *TeleportPlayerMessage::Create()
{
    return new TeleportPlayerMessage();
}

// From src/Messaging/0x0077F3E0_TeleportPlayerMessage_Clone.cpp
// FUNCTION: 0x0077F3E0
void *TeleportPlayerMessage::Clone()
{
    return new TeleportPlayerMessage(*this);
}

// From src/Messaging/0x0077F450_TeleportPlayerMessage_GetName.cpp
// FUNCTION: 0x0077F450
void *TeleportPlayerMessage::GetName()
{
    static ECBase::ECString s_name(L"TeleportPlayerMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void TeleportPlayerMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void TeleportPlayerMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void TeleportPlayerMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void TeleportPlayerMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void TeleportPlayerMessage::vf20(int,int,int,int)
{}
