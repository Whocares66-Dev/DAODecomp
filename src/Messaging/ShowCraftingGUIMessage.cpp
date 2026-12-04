// The original translation unit of the object 0x006072E0..0x006073C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ShowCraftingGUIMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

#include "HideCraftingGUIMessage.h"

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
