// Candidate for 0x00707480 GUI::GUIAchievementUnlocked::IsIconLoaded. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Resources.h"  // verified class header (tools/adopt.py)


namespace GUI {
class GUIAchievementUnlocked {
public:
    int pad0[0x148 / 4];
    Resources iconRes;
    bool IsIconLoaded();
};
}

// FUNCTION: 0x00707480
bool GUI::GUIAchievementUnlocked::IsIconLoaded()
{
    return iconRes.State() == 2;
}
