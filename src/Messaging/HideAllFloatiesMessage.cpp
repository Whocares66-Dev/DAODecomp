#include "HideAllFloatiesMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideAllFloatiesMessage::s_classInfo = {-1, 0};
unsigned int HideAllFloatiesMessage::GetType::s_guard;

// From src/Messaging/0x0070AD50_HideAllFloatiesMessage_GetType.cpp
// FUNCTION: 0x0070AD50
void *HideAllFloatiesMessage::GetType()
{
    if ((HideAllFloatiesMessage::GetType::s_guard & 1) == 0)
    {
        HideAllFloatiesMessage::GetType::s_guard = HideAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775230_HideAllFloatiesMessage_InitType.cpp
// FUNCTION: 0x00775230
void HideAllFloatiesMessage::InitType()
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

// From src/Messaging/0x00778DC0_HideAllFloatiesMessage_Create.cpp
// FUNCTION: 0x00778DC0
Messages::Message *HideAllFloatiesMessage::Create()
{
    return new HideAllFloatiesMessage();
}

// From src/Messaging/0x0077EEA0_HideAllFloatiesMessage_Clone.cpp
// FUNCTION: 0x0077EEA0
void *HideAllFloatiesMessage::Clone()
{
    return new HideAllFloatiesMessage(*this);
}

// From src/Messaging/0x0077EF10_HideAllFloatiesMessage_GetName.cpp
// FUNCTION: 0x0077EF10
void *HideAllFloatiesMessage::GetName()
{
    static ECBase::ECString s_name(L"HideAllFloatiesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideAllFloatiesMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideAllFloatiesMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideAllFloatiesMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideAllFloatiesMessage::vf20(int,int,int,int)
{}
