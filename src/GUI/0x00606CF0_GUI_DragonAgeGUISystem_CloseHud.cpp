#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x00606CF0
void GUI::DragonAgeGUISystem::CloseHud()
{
    CloseContextMenu();
    CloseScene(0x2f);
    CloseScene(0x28);
    CloseScene(0x1c);
    CloseScene(0x2a);
    CloseScene(0x2b);
    CloseScene(0x29);
    CloseScene(0x2c);
}
