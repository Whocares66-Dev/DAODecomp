#include "GUI/GUIAchievementUnlocked.h"

// FUNCTION: 0x00707C20
SmartData::SmartObject* GUI::GUIAchievementUnlocked::Clone()
{
    return new GUIAchievementUnlocked(*this);
}
