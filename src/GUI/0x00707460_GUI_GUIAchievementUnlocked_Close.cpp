// Candidate for 0x00707460 GUI::GUIAchievementUnlocked::Close.

#include "GUI/GUIScene.h"
#include "GUI/GUIAchievementUnlocked.h"
#include "Resources.h"  // verified class header (tools/adopt.py)




// FUNCTION: 0x00707460
void GUI::GUIAchievementUnlocked::Close()
{
    GUI::GUIScene::Close();
    iconRes.Release();
    loaded = false;
}
