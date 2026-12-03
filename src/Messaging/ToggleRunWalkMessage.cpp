#include "ToggleRunWalkMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ToggleRunWalkMessage::s_classInfo = {-1, 0};
unsigned int ToggleRunWalkMessage::GetType::s_guard;

// From src/Messaging/0x00771860_ToggleRunWalkMessage_GetType.cpp
// FUNCTION: 0x00771860
void *ToggleRunWalkMessage::GetType()
{
    if ((ToggleRunWalkMessage::GetType::s_guard & 1) == 0)
    {
        ToggleRunWalkMessage::GetType::s_guard = ToggleRunWalkMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007718A0_ToggleRunWalkMessage_InitType.cpp
// FUNCTION: 0x007718A0
void ToggleRunWalkMessage::InitType()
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

// From src/Messaging/0x00776CC0_ToggleRunWalkMessage_Create.cpp
// FUNCTION: 0x00776CC0
void *ToggleRunWalkMessage::Create()
{
    return new ToggleRunWalkMessage();
}

// From src/Messaging/0x00779ED0_ToggleRunWalkMessage_Clone.cpp
// FUNCTION: 0x00779ED0
void *ToggleRunWalkMessage::Clone()
{
    return new ToggleRunWalkMessage(*this);
}

// From src/Messaging/0x00779F40_ToggleRunWalkMessage_GetName.cpp
// FUNCTION: 0x00779F40
void *ToggleRunWalkMessage::GetName()
{
    static ECBase::ECString s_name(L"ToggleRunWalkMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ToggleRunWalkMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleRunWalkMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ToggleRunWalkMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ToggleRunWalkMessage::vf20(int,int,int,int)
{}
