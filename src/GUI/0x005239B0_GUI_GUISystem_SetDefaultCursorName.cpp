#include "GUI/GUISystem.h"
#include "ECBase/ECString.h"
// Candidate for 0x005239B0 GUI::GUISystem::SetDefaultCursorName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.





// FUNCTION: 0x005239B0
void GUI::GUISystem::SetDefaultCursorName(const ECBase::ECString& name)
{
    defaultCursorName = name;
}
