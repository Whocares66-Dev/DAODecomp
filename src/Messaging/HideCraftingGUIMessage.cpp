#include "PCH/GUIPCH.h"
#include "HideCraftingGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideCraftingGUIMessage::s_classInfo = {-1, 0};
unsigned int HideCraftingGUIMessage::GetType::s_guard;

// From src/Messaging/0x006060E0_HideCraftingGUIMessage_GetType.cpp
// FUNCTION: 0x006060E0
void *HideCraftingGUIMessage::GetType()
{
    if ((HideCraftingGUIMessage::GetType::s_guard & 1) == 0)
    {
        HideCraftingGUIMessage::GetType::s_guard = HideCraftingGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606120_HideCraftingGUIMessage_InitType.cpp
// FUNCTION: 0x00606120
void HideCraftingGUIMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x0060A920_HideCraftingGUIMessage_Clone.cpp
// FUNCTION: 0x0060A920
void *HideCraftingGUIMessage::Clone()
{
    return new HideCraftingGUIMessage(*this);
}

// From src/Messaging/0x0060A990_HideCraftingGUIMessage_GetName.cpp
// FUNCTION: 0x0060A990
void *HideCraftingGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideCraftingGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideCraftingGUIMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideCraftingGUIMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideCraftingGUIMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideCraftingGUIMessage::vf20(int, int, int, int)
{
}
