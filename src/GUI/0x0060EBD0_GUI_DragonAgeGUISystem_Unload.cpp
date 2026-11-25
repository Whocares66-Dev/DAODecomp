#include "GUI/GUISystem.h"
#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x0060EBD0
void GUI::DragonAgeGUISystem::Unload()
{
    CloseScene(0x29);
    SetAllGuiHighlights(false);
    UncacheAllScenes();
}
