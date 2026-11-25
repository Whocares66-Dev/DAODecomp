// Candidate for 0x00402070 EclipseGame::ShutdownGUI. Check: python tools/daocheck.py <this file>
#include "CClientExoApp.h"



#include "EclipseGame.h"


// FUNCTION: 0x00402070
bool EclipseGame::ShutdownGUI()
{
    g_clientExoApp->DestroyGUISystem();
    return true;
}
