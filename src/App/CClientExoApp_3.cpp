#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "Resources.h" // verified class header (tools/adopt.py)

// From src/App/0x005D44F0_CClientExoApp_InitializeGUISounds.cpp
// FUNCTION: 0x005D44F0
bool CClientExoApp::InitializeGUISounds()
{
    return guiSystem->vf18();
}
