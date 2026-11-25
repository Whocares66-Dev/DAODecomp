// Candidate for 0x007C9C40 GetFullMapScene. Check: python tools/daocheck.py <this file>

#include "GUI/GUISystem.h"
#include "CClientExoApp.h"


extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x007C9C40
void* GetFullMapScene(void)
{
    return g_clientExoApp->guiSystem->Scene(0xf);
}
