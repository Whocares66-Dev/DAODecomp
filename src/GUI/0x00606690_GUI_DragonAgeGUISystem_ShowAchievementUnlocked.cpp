#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"

#include "GUI/GUIAchievementUnlocked.h"

// FUNCTION: 0x00606690
bool GUI::DragonAgeGUISystem::ShowAchievementUnlocked(void* a, void* b, void* icon, float d)
{
    bool result = false;
    GUIAchievementUnlocked* ach = static_cast<GUIAchievementUnlocked*>(Scene(0x37));
    if (ach != 0) {
        ach->SetAchievement(*(const ECBase::ECString*)a, *(const ECBase::ECString*)b, *(const ECBase::ECString*)icon, d);
        if (ach->IsIconLoaded()) {
            result = true;
            ShowScene(0x37);
        }
    }
    return result;
}
