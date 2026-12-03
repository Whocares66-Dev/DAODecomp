#include "ToggleMainInterfaceMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ToggleMainInterfaceMessage::s_classInfo = {-1, 0};
unsigned int ToggleMainInterfaceMessage::GetType::s_guard;

// From src/Messaging/0x00772DF0_ToggleMainInterfaceMessage_GetType.cpp
// FUNCTION: 0x00772DF0
void *ToggleMainInterfaceMessage::GetType()
{
    if ((ToggleMainInterfaceMessage::GetType::s_guard & 1) == 0)
    {
        ToggleMainInterfaceMessage::GetType::s_guard = ToggleMainInterfaceMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772E30_ToggleMainInterfaceMessage_InitType.cpp
// FUNCTION: 0x00772E30
void ToggleMainInterfaceMessage::InitType()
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

// From src/Messaging/0x00777800_ToggleMainInterfaceMessage_Create.cpp
// FUNCTION: 0x00777800
void *ToggleMainInterfaceMessage::Create()
{
    return new ToggleMainInterfaceMessage();
}

// From src/Messaging/0x0077BBC0_ToggleMainInterfaceMessage_Clone.cpp
// FUNCTION: 0x0077BBC0
void *ToggleMainInterfaceMessage::Clone()
{
    return new ToggleMainInterfaceMessage(*this);
}

// From src/Messaging/0x0077BC30_ToggleMainInterfaceMessage_GetName.cpp
// FUNCTION: 0x0077BC30
void *ToggleMainInterfaceMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleMainInterfaceMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleMainInterfaceMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleMainInterfaceMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleMainInterfaceMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleMainInterfaceMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleMainInterfaceMessage::vf20(int,int,int,int)
{}
