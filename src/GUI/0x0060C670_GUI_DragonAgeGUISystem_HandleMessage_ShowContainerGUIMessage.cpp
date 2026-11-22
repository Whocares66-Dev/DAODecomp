#include "GUI/ShowInventoryGUIMessage.h"  // verified class header (tools/adopt.py)

namespace GUI {
class DragonAgeGUISystem {
public:
    int pad0[0x1f4 / 4];
    bool HandleMessage_ShowInventoryGUIMessage(void* message);
    bool HandleMessage_ShowContainerGUIMessage(void* message);
};
}

struct ShowContainerGUIMessageData {
    int vf0;
    int unk4;
    bool unk8;
};

struct InventoryMessage {
    GUI::ShowInventoryGUIMessage message;
    __forceinline InventoryMessage(int container, bool show) {
        message.unk4 = true;
        message.unk8 = container;
        message.unkC = show;
    }
};

// FUNCTION: 0x0060C670
bool GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage(void* message)
{
    ShowContainerGUIMessageData* m = (ShowContainerGUIMessageData*)message;
    bool v8 = m->unk8;
    int v4 = m->unk4;
    InventoryMessage msg(v4, v8);
    return HandleMessage_ShowInventoryGUIMessage(&msg.message);
}
