#include "GUI/DragonAgeGUISystem.h"
#include "ECBase/ECDynArray.h"
#include "CycleFullScreenGUIRightMessage.h"

// FUNCTION: 0x00611890
bool GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage(const ::CycleFullScreenGUIRightMessage& message)
{
    if (fullScreens.size() == 1) {
        int idx = fullScreenRing.IndexOf(fullScreens[0]);
        if (idx != -1) {
            unsigned int r = ((unsigned int)idx + 1U) % fullScreenRing.size();
            ShowOnlyFullScreen(fullScreenRing[r]);
        }
    }
    return true;
}