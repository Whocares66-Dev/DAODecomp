#include "ToggleTacticalCameraMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ToggleTacticalCameraMessage::s_classInfo = {-1, 0};
unsigned int ToggleTacticalCameraMessage::GetType::s_guard;

// From src/Messaging/0x00771900_ToggleTacticalCameraMessage_GetType.cpp
// FUNCTION: 0x00771900
void *ToggleTacticalCameraMessage::GetType()
{
    if ((ToggleTacticalCameraMessage::GetType::s_guard & 1) == 0)
    {
        ToggleTacticalCameraMessage::GetType::s_guard = ToggleTacticalCameraMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771940_ToggleTacticalCameraMessage_InitType.cpp
// FUNCTION: 0x00771940
void ToggleTacticalCameraMessage::InitType()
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

// From src/Messaging/0x00776D20_ToggleTacticalCameraMessage_Create.cpp
// FUNCTION: 0x00776D20
void *ToggleTacticalCameraMessage::Create()
{
    return new ToggleTacticalCameraMessage();
}

// From src/Messaging/0x00779FB0_ToggleTacticalCameraMessage_Clone.cpp
// FUNCTION: 0x00779FB0
void *ToggleTacticalCameraMessage::Clone()
{
    return new ToggleTacticalCameraMessage(*this);
}

// From src/Messaging/0x0077A020_ToggleTacticalCameraMessage_GetName.cpp
// FUNCTION: 0x0077A020
void *ToggleTacticalCameraMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleTacticalCameraMessage");
    return (void *)&s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleTacticalCameraMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleTacticalCameraMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleTacticalCameraMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleTacticalCameraMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleTacticalCameraMessage::vf20(int,int,int,int)
{}
