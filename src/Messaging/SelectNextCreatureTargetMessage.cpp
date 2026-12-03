#include "SelectNextCreatureTargetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectNextCreatureTargetMessage::s_classInfo = {-1, 0};
unsigned int SelectNextCreatureTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772A80_SelectNextCreatureTargetMessage_GetType.cpp
// FUNCTION: 0x00772A80
void *SelectNextCreatureTargetMessage::GetType()
{
    if ((SelectNextCreatureTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCreatureTargetMessage::GetType::s_guard = SelectNextCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772AC0_SelectNextCreatureTargetMessage_InitType.cpp
// FUNCTION: 0x00772AC0
void SelectNextCreatureTargetMessage::InitType()
{
    if ((SelectNextCreatureTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCreatureTargetMessage::GetType::s_guard = SelectNextCreatureTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00777520_SelectNextCreatureTargetMessage_Create.cpp
// FUNCTION: 0x00777520
Messages::Message *SelectNextCreatureTargetMessage::Create()
{
    return new SelectNextCreatureTargetMessage();
}

// From src/Messaging/0x0077B840_SelectNextCreatureTargetMessage_Clone.cpp
// FUNCTION: 0x0077B840
void *SelectNextCreatureTargetMessage::Clone()
{
    return new SelectNextCreatureTargetMessage(*this);
}

// From src/Messaging/0x0077B8B0_SelectNextCreatureTargetMessage_GetName.cpp
// FUNCTION: 0x0077B8B0
void *SelectNextCreatureTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextCreatureTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextCreatureTargetMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextCreatureTargetMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextCreatureTargetMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectNextCreatureTargetMessage::vf20(int,int,int,int)
{}
