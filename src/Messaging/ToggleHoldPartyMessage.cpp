#include "ToggleHoldPartyMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ToggleHoldPartyMessage::s_classInfo = {-1, 0};
unsigned int ToggleHoldPartyMessage::GetType::s_guard;

// From src/Messaging/0x00773EF0_ToggleHoldPartyMessage_GetType.cpp
// FUNCTION: 0x00773EF0
void *ToggleHoldPartyMessage::GetType()
{
    if ((ToggleHoldPartyMessage::GetType::s_guard & 1) == 0)
    {
        ToggleHoldPartyMessage::GetType::s_guard = ToggleHoldPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773F30_ToggleHoldPartyMessage_InitType.cpp
// FUNCTION: 0x00773F30
void ToggleHoldPartyMessage::InitType()
{
    if ((ToggleHoldPartyMessage::GetType::s_guard & 1) == 0)
    {
        ToggleHoldPartyMessage::GetType::s_guard = ToggleHoldPartyMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00776470_ToggleHoldPartyMessage_Create.cpp
// FUNCTION: 0x00776470
void *ToggleHoldPartyMessage::Create()
{
    return new ToggleHoldPartyMessage();
}

// From src/Messaging/0x0077D540_ToggleHoldPartyMessage_Clone.cpp
// FUNCTION: 0x0077D540
void *ToggleHoldPartyMessage::Clone()
{
    return new ToggleHoldPartyMessage(*this);
}

// From src/Messaging/0x0077D5B0_ToggleHoldPartyMessage_GetName.cpp
// FUNCTION: 0x0077D5B0
void *ToggleHoldPartyMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleHoldPartyMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleHoldPartyMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleHoldPartyMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleHoldPartyMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleHoldPartyMessage::vf20(int,int,int,int)
{}
