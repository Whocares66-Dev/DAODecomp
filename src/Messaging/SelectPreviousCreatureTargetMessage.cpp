#include "SelectPreviousCreatureTargetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectPreviousCreatureTargetMessage::s_classInfo = {-1, 0};
unsigned int SelectPreviousCreatureTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772B20_SelectPreviousCreatureTargetMessage_GetType.cpp
// FUNCTION: 0x00772B20
void *SelectPreviousCreatureTargetMessage::GetType()
{
    if ((SelectPreviousCreatureTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousCreatureTargetMessage::GetType::s_guard = SelectPreviousCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x00772B60_SelectPreviousCreatureTargetMessage_InitType.cpp
// FUNCTION: 0x00772B60
void SelectPreviousCreatureTargetMessage::InitType()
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

// From src/Messaging/0x00777580_SelectPreviousCreatureTargetMessage_Create.cpp
// FUNCTION: 0x00777580
Messages::Message *SelectPreviousCreatureTargetMessage::Create()
{
    return new SelectPreviousCreatureTargetMessage();
}

// From src/Messaging/0x0077B920_SelectPreviousCreatureTargetMessage_Clone.cpp
// FUNCTION: 0x0077B920
void *SelectPreviousCreatureTargetMessage::Clone()
{
    return new SelectPreviousCreatureTargetMessage(*this);
}

// From src/Messaging/0x0077B990_SelectPreviousCreatureTargetMessage_GetName.cpp
// FUNCTION: 0x0077B990
void *SelectPreviousCreatureTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousCreatureTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousCreatureTargetMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousCreatureTargetMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousCreatureTargetMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPreviousCreatureTargetMessage::vf20(int,int,int,int)
{}
