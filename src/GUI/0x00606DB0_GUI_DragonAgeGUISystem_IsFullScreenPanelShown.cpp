#include "GUI/GUIScene.h"
#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x00606DB0
int GUI::DragonAgeGUISystem::IsFullScreenPanelShown()
{
    if (((GUIScene*)Scene(0))->shown == false &&
        ((GUIScene*)Scene(0x2e))->shown == false &&
        ((GUIScene*)Scene(8))->shown == false &&
        ((GUIScene*)Scene(9))->shown == false &&
        ((GUIScene*)Scene(10))->shown == false &&
        ((GUIScene*)Scene(0xd))->shown == false &&
        ((GUIScene*)Scene(0xf))->shown == false &&
        ((GUIScene*)Scene(0x10))->shown == false &&
        ((GUIScene*)Scene(0x16))->shown == false &&
        ((GUIScene*)Scene(0x17))->shown == false &&
        ((GUIScene*)Scene(0x20))->shown == false &&
        ((GUIScene*)Scene(0x26))->shown == false) return 0;
    return 1;
}
