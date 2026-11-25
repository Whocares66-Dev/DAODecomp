#include "GUI/DragonAgeGUISystem.h"
#include "HideFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)
#include "ToggleFullScreenGUIMessage.h"

// FUNCTION: 0x0060F2A0
bool GUI::DragonAgeGUISystem::HandleMessage_ToggleFullScreenGUIMessage(const ::ToggleFullScreenGUIMessage& message)
{
    unsigned int id = (unsigned int)SceneIdByName(message.name);
    if (id != 0xffffffff) {
        if (fullScreens.InlineSize() != 0) {
            if (fullScreens.Back() == id) {
                HideFullScreenGUIMessage msg;
                HandleMessage_HideFullScreenGUIMessage(msg);
                return true;
            }
        }
        HandleMessage_SetFullScreenGUIMessage(SetFullScreenGUIMessage(message.name));
        return true;
    }
    return false;
}
