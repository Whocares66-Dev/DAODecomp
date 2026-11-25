#include "GUI/GUIAchievementUnlocked.h"

extern unsigned int DAT_00AF0468;

// FUNCTION: 0x007074A0
void GUI::GUIAchievementUnlocked::SetAchievement(const ECBase::ECString& name, const ECBase::ECString& description, const ECBase::ECString& icon, float d)
{
    if (!loaded) {
        loaded = true;
        attr0C0.Set(name);
        attr0E8.Set(description);
        attr110.Set(icon.ToLowerAscii() + L".dds");
        attr138.Set(d);
        iconRes = Resources::FindNoWait(attr110.GetValueAddress(), DAT_00AF0468);
    }
}
