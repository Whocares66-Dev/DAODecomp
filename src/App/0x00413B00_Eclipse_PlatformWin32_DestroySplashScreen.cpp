// Candidate for 0x00413B00 Eclipse::PlatformWin32::DestroySplashScreen. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)
#include "Eclipse/SplashScreen.h"  // verified class header (tools/adopt.py)
#include "Eclipse/PlatformWin32.h"


extern Eclipse::SplashScreen g_splashScreen;

// FUNCTION: 0x00413B00
void Eclipse::PlatformWin32::DestroySplashScreen()
{
    g_splashScreen.Destroy();
}
