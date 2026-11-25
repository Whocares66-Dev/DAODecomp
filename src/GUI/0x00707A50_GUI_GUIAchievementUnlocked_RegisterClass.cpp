#include "GUI/GUIAchievementUnlocked.h"
#pragma warning(disable: 4716)

// FUNCTION: 0x00707A50
int GUI::GUIAchievementUnlocked::RegisterClass()
{
    if (StaticClassInfo()->id == -1) {
        if (static_cast<Messages::ClassInfo* (*)(...)>(&GUIScene::GetClassInfo)()->id == -1) {
            SmartData::SmartObject::RegisterClass();
        }
    }
}
