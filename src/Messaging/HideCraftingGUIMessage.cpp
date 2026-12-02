#include "HideCraftingGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideCraftingGUIMessage::s_classInfo = {-1, 0};
unsigned int HideCraftingGUIMessage::GetType::s_guard;

// From src/Messaging/0x006060E0_HideCraftingGUIMessage_GetType.cpp
// FUNCTION: 0x006060E0
void *HideCraftingGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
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

// From src/Messaging/0x00607360_HideCraftingGUIMessage_Create.cpp
// FUNCTION: 0x00607360
void *HideCraftingGUIMessage::Create()
{
    return new HideCraftingGUIMessage();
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
