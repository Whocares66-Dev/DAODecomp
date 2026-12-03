#include "ToggleFullPartySelectMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ToggleFullPartySelectMessage::s_classInfo = {-1, 0};
unsigned int ToggleFullPartySelectMessage::GetType::s_guard;

// From src/Messaging/0x00773E50_ToggleFullPartySelectMessage_GetType.cpp
// FUNCTION: 0x00773E50
void *ToggleFullPartySelectMessage::GetType()
{
    if ((ToggleFullPartySelectMessage::GetType::s_guard & 1) == 0)
    {
        ToggleFullPartySelectMessage::GetType::s_guard = ToggleFullPartySelectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773E90_ToggleFullPartySelectMessage_InitType.cpp
// FUNCTION: 0x00773E90
void ToggleFullPartySelectMessage::InitType()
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

// From src/Messaging/0x00776410_ToggleFullPartySelectMessage_Create.cpp
// FUNCTION: 0x00776410
Messages::Message *ToggleFullPartySelectMessage::Create()
{
    return new ToggleFullPartySelectMessage();
}

// From src/Messaging/0x0077D460_ToggleFullPartySelectMessage_Clone.cpp
// FUNCTION: 0x0077D460
void *ToggleFullPartySelectMessage::Clone()
{
    return new ToggleFullPartySelectMessage(*this);
}

// From src/Messaging/0x0077D4D0_ToggleFullPartySelectMessage_GetName.cpp
// FUNCTION: 0x0077D4D0
void *ToggleFullPartySelectMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleFullPartySelectMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleFullPartySelectMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleFullPartySelectMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleFullPartySelectMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleFullPartySelectMessage::vf20(int,int,int,int)
{}
