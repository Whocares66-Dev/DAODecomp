// Candidate for 0x005D42C0 CClientExoApp::DestroyInstance.

#include "CClientExoApp.h"



// FUNCTION: 0x005D42C0
void CClientExoApp::DestroyInstance()
{
    if (g_clientExoApp != 0) {
        delete g_clientExoApp;
        g_clientExoApp = 0;
    }
}
