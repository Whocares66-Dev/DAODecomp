#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GraphicsStructures/SelectionBox.h"

// FUNCTION: 0x00524880
GUI::GUISystem::~GUISystem()
{
    scenes.DeleteAll();
    delete field80;
    field80 = 0;
    delete selectionBox;
    selectionBox = 0;
}
