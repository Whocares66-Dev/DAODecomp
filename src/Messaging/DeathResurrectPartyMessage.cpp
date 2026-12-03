#include "DeathResurrectPartyMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DeathResurrectPartyMessage::s_classInfo = {-1, 0};
unsigned int DeathResurrectPartyMessage::GetType::s_guard;

// From src/Messaging/0x007755D0_DeathResurrectPartyMessage_GetType.cpp
// FUNCTION: 0x007755D0
void *DeathResurrectPartyMessage::GetType()
{
    if ((DeathResurrectPartyMessage::GetType::s_guard & 1) == 0)
    {
        DeathResurrectPartyMessage::GetType::s_guard = DeathResurrectPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775610_DeathResurrectPartyMessage_InitType.cpp
// FUNCTION: 0x00775610
void DeathResurrectPartyMessage::InitType()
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

// From src/Messaging/0x00779140_DeathResurrectPartyMessage_Create.cpp
// FUNCTION: 0x00779140
void *DeathResurrectPartyMessage::Create()
{
    return new DeathResurrectPartyMessage();
}

// From src/Messaging/0x0077F4C0_DeathResurrectPartyMessage_Clone.cpp
// FUNCTION: 0x0077F4C0
void *DeathResurrectPartyMessage::Clone()
{
    return new DeathResurrectPartyMessage(*this);
}

// From src/Messaging/0x0077F530_DeathResurrectPartyMessage_GetName.cpp
// FUNCTION: 0x0077F530
void *DeathResurrectPartyMessage::GetName()
{
    static ECBase::ECString s_name(L"DeathResurrectPartyMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DeathResurrectPartyMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DeathResurrectPartyMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeathResurrectPartyMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeathResurrectPartyMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DeathResurrectPartyMessage::vf20(int,int,int,int)
{}
