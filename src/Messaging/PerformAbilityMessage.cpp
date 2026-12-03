#include "PerformAbilityMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformAbilityMessage::s_classInfo = {-1, 0};
unsigned int PerformAbilityMessage::GetType::s_guard;

// From src/Messaging/0x00772620_PerformAbilityMessage_GetType.cpp
// FUNCTION: 0x00772620
void *PerformAbilityMessage::GetType()
{
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772660_PerformAbilityMessage_InitType.cpp
// FUNCTION: 0x00772660
void PerformAbilityMessage::InitType()
{
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00775FF0_PerformAbilityMessage_Create.cpp
// FUNCTION: 0x00775FF0
void *PerformAbilityMessage::Create()
{
    return new PerformAbilityMessage();
}

// From src/Messaging/0x0077B210_PerformAbilityMessage_Clone.cpp
// FUNCTION: 0x0077B210
void *PerformAbilityMessage::Clone()
{
    return new PerformAbilityMessage(*this);
}

// From src/Messaging/0x0077B290_PerformAbilityMessage_GetName.cpp
// FUNCTION: 0x0077B290
void *PerformAbilityMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformAbilityMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformAbilityMessage::vf20(int,int,int,int)
{}
