// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDManager.h"

__forceinline void CLCDManager::Shutdown()
{
    m_Gfx.Shutdown();
}

// Shuts down the screen graphics before destroying the graphics member and collection base.
// FUNCTION: 0x00899620
CLCDManager::~CLCDManager() {
    Shutdown();
}
