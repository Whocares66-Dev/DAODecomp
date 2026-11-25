#include "GUI/GUISystem.h"
#include "GraphicsStructures/SelectionBox.h"

// FUNCTION: 0x00524240
GUI::GUISystem::GUISystem() : cachedSceneIds(0), guiVisible(true), field80(0), testString(L"Default"), testInt(0), testInt2(0), testBool(false), selectionBox(0), debugMoviesUnderMouse(false), rect(GUIManager::Get()->GetScreenRect()), viewportFlag(false), defaultCursorName(L"standard"), scaleformManager(0), debugDirtyTokenObservers(false)
{
    g_GUISystem = this;
    selectionBox = new GraphicsStructures::SelectionBox(0xff, 0xcc, 0, 0xff);
    AddNamedMember(L"DebugDirtyTokenObservers", &debugDirtyTokenObservers);
    AddNamedMember(L"DebugMoviesUnderMouse", &debugMoviesUnderMouse);
    AddNamedMember(L"TestString", &testString);
    AddNamedMember(L"TestInt", &testInt);
    AddNamedMember(L"TestInt2", &testInt2);
    AddNamedMember(L"TestBool", &testBool);
}
