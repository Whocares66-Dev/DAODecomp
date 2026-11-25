// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDManager.h"

#pragma inline_depth(0)
// Constructs the LCD collection and graphics context, then clears the screen timers.
// FUNCTION: 0x00899470
CLCDManager::CLCDManager(void)
{
    m_dwElapsedTime = 0;
    m_dwExpirationTime = 0;
    m_dwStartTime = 0;
}
