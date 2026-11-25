// Candidate for 0x005239D0 GUI::GUISystem::DisplayStatusMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "FloatyLayer.h"
#include "GUI/GUISystem.h"

// FUNCTION: 0x005239D0
void GUI::GUISystem::DisplayStatusMessage(void* text, unsigned int colour)
{
    FloatyLayer::Get()->DisplayStatusMessage(text, colour);
}
