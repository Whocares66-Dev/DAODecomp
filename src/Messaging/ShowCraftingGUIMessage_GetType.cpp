// The original translation unit of the object 0x00606040..0x006060E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ShowCraftingGUIMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x00606040_ShowCraftingGUIMessage_GetType.cpp
// FUNCTION: 0x00606040
void *ShowCraftingGUIMessage::GetType()
{
    if ((ShowCraftingGUIMessage::GetType::s_guard & 1) == 0)
    {
        ShowCraftingGUIMessage::GetType::s_guard = ShowCraftingGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606080_ShowCraftingGUIMessage_InitType.cpp
// FUNCTION: 0x00606080
void ShowCraftingGUIMessage::InitType()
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
