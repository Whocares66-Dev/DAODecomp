#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x006116B0
SmartData::SmartObject* GUI::DragonAgeGUISystem::Clone()
{
    return new DragonAgeGUISystem(*this);
}
