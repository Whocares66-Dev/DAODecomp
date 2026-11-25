// Candidate for 0x005D6B30 CClientExoApp::GetControlledCreatureArea. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CClientExoApp.h"

// FUNCTION: 0x005D6B30
CCArea* CClientExoApp::GetControlledCreatureArea()
{
    return (CCArea*)(GetAreaById(GetControlledCreatureAreaId()));
}
