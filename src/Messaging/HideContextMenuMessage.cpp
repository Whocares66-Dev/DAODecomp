#include "HideContextMenuMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideContextMenuMessage::s_classInfo = {-1, 0};
unsigned int HideContextMenuMessage::GetType::s_guard;

// From src/Messaging/0x00773A90_HideContextMenuMessage_GetType.cpp
// FUNCTION: 0x00773A90
void *HideContextMenuMessage::GetType()
{
    if ((HideContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        HideContextMenuMessage::GetType::s_guard = HideContextMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773AD0_HideContextMenuMessage_InitType.cpp
// FUNCTION: 0x00773AD0
void HideContextMenuMessage::InitType()
{
    if ((HideContextMenuMessage::GetType::s_guard & 1) == 0)
    {
        HideContextMenuMessage::GetType::s_guard = HideContextMenuMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778530_HideContextMenuMessage_Create.cpp
// FUNCTION: 0x00778530
void *HideContextMenuMessage::Create()
{
    return new HideContextMenuMessage();
}

// From src/Messaging/0x0077CF10_HideContextMenuMessage_Clone.cpp
// FUNCTION: 0x0077CF10
void *HideContextMenuMessage::Clone()
{
    return new HideContextMenuMessage(*this);
}

// From src/Messaging/0x0077CF80_HideContextMenuMessage_GetName.cpp
// FUNCTION: 0x0077CF80
void *HideContextMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"HideContextMenuMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideContextMenuMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideContextMenuMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideContextMenuMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideContextMenuMessage::vf20(int,int,int,int)
{}
