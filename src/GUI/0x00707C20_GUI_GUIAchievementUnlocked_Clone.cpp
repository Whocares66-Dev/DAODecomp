// Candidate for 0x00707C20 GUI::GUIAchievementUnlocked::Clone.

#include "GUI/GUIScene.h"
#include "GUI/GUIAchievementUnlocked.h"
#include "Resources.h"  // verified class header (tools/adopt.py)




// FUNCTION: 0x00707C20
void* GUI::GUIAchievementUnlocked::Clone()
{
    return new GUIAchievementUnlocked(*this);
}
