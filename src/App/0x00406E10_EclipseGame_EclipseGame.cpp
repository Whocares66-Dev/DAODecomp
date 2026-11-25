#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include <list>
#include <string>
#include <vector>
#include "CClientExoApp.h"
#include "EclipseGame.h"


namespace Eclipse {
void __cdecl DestroyGraphics();
}



// FUNCTION: 0x00406E10
EclipseGame::~EclipseGame()
{
    CClientExoApp::DestroyInstance();
    Eclipse::DestroyGraphics();
}
