#include "GUI/DragonAgeGUISystem.h"
#include "HideFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {

}





// FUNCTION: 0x0060B3C0
bool GUI::DragonAgeGUISystem::HandleMessage_HideCraftingGUIMessage(const ::HideCraftingGUIMessage& message_)
{
    void* message = (void*)&message_;
    HideFullScreenGUIMessage local;
    HandleMessage_HideFullScreenGUIMessage(local);
    return true;
}
