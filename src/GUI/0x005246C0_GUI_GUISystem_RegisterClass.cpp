#include "GUI/GUISystem.h"
#pragma warning(disable: 4716)

// FUNCTION: 0x005246C0
int GUI::GUISystem::RegisterClass()
{
    if (StaticClassInfo()->id == -1) {
        if (IGUISystem::StaticClassIdPtr()->id == -1) {
            SmartData::SmartObject::RegisterClass();
        }
        GUISystem::RegisterMessageHandlers();
    }
}
