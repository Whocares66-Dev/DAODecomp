#include "GUI/DragonAgeGUISystem.h"
#include "ECBase/ECDynArray.h"
#include "CycleFullScreenGUILeftMessage.h"

// FUNCTION: 0x006117B0
bool GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage(const ::CycleFullScreenGUILeftMessage& message)
{
    if (fullScreens.size() == 1) {
        int idx = fullScreenRing.IndexOf(fullScreens[0]);
        if (idx != -1) {
            unsigned int r = (fullScreenRing.size() + (unsigned int)idx - 1U) % fullScreenRing.size();
            ShowOnlyFullScreen(fullScreenRing[r]);
        }
    }
    return true;
}