#include "GUI/DragonAgeGUISystem.h"
#pragma warning(disable: 4716)

// FUNCTION: 0x00616990
int GUI::DragonAgeGUISystem::RegisterClass()
{
    if (StaticClassInfo()->id == -1) {
        GUISystem::RegisterClass();
        DragonAgeGUISystem::RegisterMessageHandlers();
    }
}
