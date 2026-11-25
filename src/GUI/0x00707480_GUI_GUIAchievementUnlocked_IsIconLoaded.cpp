// Candidate for 0x00707480 GUI::GUIAchievementUnlocked::IsIconLoaded. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GUI/GUIAchievementUnlocked.h"
#include "Resources.h"  // verified class header (tools/adopt.py)




// FUNCTION: 0x00707480
bool GUI::GUIAchievementUnlocked::IsIconLoaded()
{
    return iconRes.State() == 2;
}
