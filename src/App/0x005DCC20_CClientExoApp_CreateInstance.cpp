#include "CClientExoApp.h"



// FUNCTION: 0x005DCC20
void* CClientExoApp::CreateInstance()
{
    if (g_clientExoApp == 0) {
        g_clientExoApp = new CClientExoApp();
    }
    return g_clientExoApp;
}
