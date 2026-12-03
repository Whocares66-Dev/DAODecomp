#include "CycleFullScreenGUIRightMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CycleFullScreenGUIRightMessage::s_classInfo = {-1, 0};
unsigned int CycleFullScreenGUIRightMessage::GetType::s_guard;

// From src/Messaging/0x007730B0_CycleFullScreenGUIRightMessage_GetType.cpp
// FUNCTION: 0x007730B0
void *CycleFullScreenGUIRightMessage::GetType()
{
    if ((CycleFullScreenGUIRightMessage::GetType::s_guard & 1) == 0)
    {
        CycleFullScreenGUIRightMessage::GetType::s_guard = CycleFullScreenGUIRightMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007730F0_CycleFullScreenGUIRightMessage_InitType.cpp
// FUNCTION: 0x007730F0
void CycleFullScreenGUIRightMessage::InitType()
{
    if ((CycleFullScreenGUIRightMessage::GetType::s_guard & 1) == 0)
    {
        CycleFullScreenGUIRightMessage::GetType::s_guard = CycleFullScreenGUIRightMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00777A80_CycleFullScreenGUIRightMessage_Create.cpp
// FUNCTION: 0x00777A80
void *CycleFullScreenGUIRightMessage::Create()
{
    return new CycleFullScreenGUIRightMessage();
}

// From src/Messaging/0x0077BF40_CycleFullScreenGUIRightMessage_Clone.cpp
// FUNCTION: 0x0077BF40
void *CycleFullScreenGUIRightMessage::Clone()
{
    return new CycleFullScreenGUIRightMessage(*this);
}

// From src/Messaging/0x0077BFB0_CycleFullScreenGUIRightMessage_GetName.cpp
// FUNCTION: 0x0077BFB0
void *CycleFullScreenGUIRightMessage::GetName()
{
    static ECBase::ECString s_name(L"CycleFullScreenGUIRightMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CycleFullScreenGUIRightMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CycleFullScreenGUIRightMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CycleFullScreenGUIRightMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CycleFullScreenGUIRightMessage::vf20(int,int,int,int)
{}
