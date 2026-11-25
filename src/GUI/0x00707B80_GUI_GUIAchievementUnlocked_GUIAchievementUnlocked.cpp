#include "GUI/GUIAchievementUnlocked.h"

// GUIAchievementUnlocked declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x00707B80 GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked
void EmitGUIAchievementUnlockedDestructor(GUI::GUIAchievementUnlocked* object)
{
    object->GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked();
}
