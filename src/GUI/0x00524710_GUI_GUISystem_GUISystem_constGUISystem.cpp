#include "GUI/GUISystem.h"

// FUNCTION: 0x00524710
GUI::GUISystem::GUISystem(const GUISystem& other)
    : IGUISystem(), scenes(), cachedSceneIds(0), guiVisible(true), field80(0),
      testString(ECBase::ECString()), testInt(0), testInt2(0), testBool(false), selectionBox(0),
      debugMoviesUnderMouse(false), rect(), defaultCursorName(), scaleformManager(0), debugDirtyTokenObservers(false)
{
}
