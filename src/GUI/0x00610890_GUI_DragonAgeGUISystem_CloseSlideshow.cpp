// Stand-in class: virtual slots 0..14 in order; slot 14 (+0x38) is CloseScene.
#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x00610890
void GUI::DragonAgeGUISystem::CloseSlideshow()
{
    CloseScene(0x30);
}
