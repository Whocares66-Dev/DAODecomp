#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x00606D50
void GUI::DragonAgeGUISystem::HideHud()
{
    CloseContextMenu();
    HideScene(0x2f);
    HideScene(0x28);
    HideScene(0x1c);
    HideScene(0x2a);
    HideScene(0x2b);
    HideScene(0x29);
    HideScene(0x2c);
}
