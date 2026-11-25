#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x006065C0
void GUI::DragonAgeGUISystem::CacheInGameScenes()
{
    scaleformManager->PreloadSharedAtlases();
    CacheScene(8);
    CacheScene(0x3b);
    CacheScene(0x3c);
    CacheScene(0x2f);
    CacheScene(0x28);
    CacheScene(0x1c);
    CacheScene(0x2a);
    CacheScene(0x2b);
    CacheScene(0x29);
    CacheScene(0x2c);
    CacheScene(0x37);
}
