// The original translation unit of the object 0x00606040..0x0060A920 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ShowCraftingGUIMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "HideCraftingGUIMessage.h"

Messages::ClassInfo ShowCraftingGUIMessage::s_classInfo = {-1, 0};

unsigned int ShowCraftingGUIMessage::GetType::s_guard;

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

// From src/Messaging/0x006072E0_ShowCraftingGUIMessage_Create.cpp
// FUNCTION: 0x006072E0
void *ShowCraftingGUIMessage::Create()
{
    ShowCraftingGUIMessage *p = new ShowCraftingGUIMessage();
    return p;
}

// From src/Messaging/0x00607360_HideCraftingGUIMessage_Create.cpp
// FUNCTION: 0x00607360
void *HideCraftingGUIMessage::Create()
{
    return new HideCraftingGUIMessage();
}

// From src/Messaging/0x0060A840_ShowCraftingGUIMessage_Clone.cpp
// FUNCTION: 0x0060A840
void *ShowCraftingGUIMessage::Clone()
{
    ShowCraftingGUIMessage *p = new ShowCraftingGUIMessage(*this);
    return p;
}

// From src/Messaging/0x0060A8B0_ShowCraftingGUIMessage_GetName.cpp
// FUNCTION: 0x0060A8B0
void *ShowCraftingGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowCraftingGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowCraftingGUIMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void ShowCraftingGUIMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowCraftingGUIMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowCraftingGUIMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowCraftingGUIMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void ShowCraftingGUIMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&craftingSkillId);
}
