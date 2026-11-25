#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x006116B0
void* GUI::DragonAgeGUISystem::Clone()
{
    return new DragonAgeGUISystem(*this);
}
