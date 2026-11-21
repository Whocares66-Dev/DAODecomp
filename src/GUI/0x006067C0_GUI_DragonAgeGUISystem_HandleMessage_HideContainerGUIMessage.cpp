#include "GUI/HideInventoryGUIMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

namespace GUI {

}

namespace GUI {
class DragonAgeGUISystem {
public:
    int pad0[0x1f4 / 4];
    bool HandleMessage_HideInventoryGUIMessage(void* message);
    bool HandleMessage_HideContainerGUIMessage(void* message);
};
}

// FUNCTION: 0x006067C0
bool GUI::DragonAgeGUISystem::HandleMessage_HideContainerGUIMessage(void* message)
{
    GUI::HideInventoryGUIMessage msg;
    return HandleMessage_HideInventoryGUIMessage(&msg);
}
