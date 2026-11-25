#include "GUI/DragonAgeGUISystem.h"
#include "GUI/HideInventoryGUIMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {

}

namespace GUI {

}



// FUNCTION: 0x006067C0
bool GUI::DragonAgeGUISystem::HandleMessage_HideContainerGUIMessage(void* message)
{
    GUI::HideInventoryGUIMessage msg;
    return HandleMessage_HideInventoryGUIMessage(&msg);
}
