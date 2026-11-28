// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDManager.h"
#pragma inline_depth(0)

// FUNCTION: 0x00899550
__forceinline void CLCDManager::Shutdown()
{
    m_Gfx.Shutdown();
}

// From src/ThirdParty_LogitechLCD/0x00899470_FUN_00899470.cpp
// FUNCTION: 0x00899470
CLCDManager::CLCDManager(void)
{
    m_dwElapsedTime = 0;
    m_dwExpirationTime = 0;
    m_dwStartTime = 0;
}

// From src/ThirdParty_LogitechLCD/0x00899620_FUN_00899620.cpp
// FUNCTION: 0x00899620
CLCDManager::~CLCDManager()
{
    Shutdown();
}
