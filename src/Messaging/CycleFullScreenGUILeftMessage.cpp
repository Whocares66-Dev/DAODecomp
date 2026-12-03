#include "CycleFullScreenGUILeftMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CycleFullScreenGUILeftMessage::s_classInfo = {-1, 0};
unsigned int CycleFullScreenGUILeftMessage::GetType::s_guard;

// From src/Messaging/0x00606180_CycleFullScreenGUILeftMessage_GetType.cpp
// FUNCTION: 0x00606180
void *CycleFullScreenGUILeftMessage::GetType()
{
    if ((CycleFullScreenGUILeftMessage::GetType::s_guard & 1) == 0)
    {
        CycleFullScreenGUILeftMessage::GetType::s_guard = CycleFullScreenGUILeftMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773050_CycleFullScreenGUILeftMessage_InitType.cpp
// FUNCTION: 0x00773050
void CycleFullScreenGUILeftMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00777A20_CycleFullScreenGUILeftMessage_Create.cpp
// FUNCTION: 0x00777A20
void *CycleFullScreenGUILeftMessage::Create()
{
    return new CycleFullScreenGUILeftMessage();
}

// From src/Messaging/0x0077BE60_CycleFullScreenGUILeftMessage_Clone.cpp
// FUNCTION: 0x0077BE60
void *CycleFullScreenGUILeftMessage::Clone()
{
    return new CycleFullScreenGUILeftMessage(*this);
}

// From src/Messaging/0x0077BED0_CycleFullScreenGUILeftMessage_GetName.cpp
// FUNCTION: 0x0077BED0
void *CycleFullScreenGUILeftMessage::GetName()
{
    static ECBase::ECString s_name(L"CycleFullScreenGUILeftMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CycleFullScreenGUILeftMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CycleFullScreenGUILeftMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CycleFullScreenGUILeftMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CycleFullScreenGUILeftMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CycleFullScreenGUILeftMessage::vf20(int,int,int,int)
{}
