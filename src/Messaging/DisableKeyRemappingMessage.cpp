#include "DisableKeyRemappingMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DisableKeyRemappingMessage::s_classInfo = {-1, 0};
unsigned int DisableKeyRemappingMessage::GetType::s_guard;

// From src/Messaging/0x00775DF0_DisableKeyRemappingMessage_GetType.cpp
// FUNCTION: 0x00775DF0
void *DisableKeyRemappingMessage::GetType()
{
    if ((DisableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        DisableKeyRemappingMessage::GetType::s_guard = DisableKeyRemappingMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775E30_DisableKeyRemappingMessage_InitType.cpp
// FUNCTION: 0x00775E30
void DisableKeyRemappingMessage::InitType()
{
    if ((DisableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        DisableKeyRemappingMessage::GetType::s_guard = DisableKeyRemappingMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00779710_DisableKeyRemappingMessage_Create.cpp
// FUNCTION: 0x00779710
Messages::Message *DisableKeyRemappingMessage::Create()
{
    return new DisableKeyRemappingMessage();
}

// From src/Messaging/0x0077FDA0_DisableKeyRemappingMessage_Clone.cpp
// FUNCTION: 0x0077FDA0
void *DisableKeyRemappingMessage::Clone()
{
    return new DisableKeyRemappingMessage(*this);
}

// From src/Messaging/0x0077FE10_DisableKeyRemappingMessage_GetName.cpp
// FUNCTION: 0x0077FE10
void *DisableKeyRemappingMessage::GetName()
{
    static ECBase::ECString s_name(L"DisableKeyRemappingMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisableKeyRemappingMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisableKeyRemappingMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisableKeyRemappingMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisableKeyRemappingMessage::vf20(int,int,int,int)
{}
