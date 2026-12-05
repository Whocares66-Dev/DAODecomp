// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDManager.h"
#pragma hdrstop
#pragma inline_depth(0)

// From src/ThirdParty_LogitechLCD/0x00899470_FUN_00899470.cpp
// FUNCTION: 0x00899470
CLCDManager::CLCDManager(void)
{
    m_dwElapsedTime = 0;
    m_dwExpirationTime = 0;
    m_dwStartTime = 0;
}

// FUNCTION: 0x00899550
__forceinline void CLCDManager::Shutdown()
{
    m_Gfx.Shutdown();
}

// From src/ThirdParty_LogitechLCD/0x00899620_FUN_00899620.cpp
// FUNCTION: 0x00899620
CLCDManager::~CLCDManager()
{
    Shutdown();
}

#pragma inline_depth()

HRESULT CLCDManager::Initialize()
{
    HRESULT hRes = CLCDCollection::Initialize();
    if (FAILED(hRes))
    {
        Shutdown();
        return hRes;
    }

    SetOrigin(0, 0);
    SetSize(160, 43);

    hRes = m_Gfx.Initialize(GetWidth(), GetHeight());
    if (FAILED(hRes))
    {
        Shutdown();
        return hRes;
    }

    return S_OK;
}

lgLcdBitmap160x43x1 *CLCDManager::GetLCDScreen()
{
    return m_Gfx.GetLCDScreen();
}

HRESULT CLCDManager::Draw()
{
    if (m_Gfx.GetHDC() == NULL || m_Gfx.GetHBITMAP() == NULL)
        return E_FAIL;

    m_Gfx.BeginDraw();
    m_Gfx.ClearScreen();
    OnDraw(m_Gfx);
    m_Gfx.EndDraw();

    return S_OK;
}

void CLCDManager::Update(DWORD timestamp)
{
    m_dwElapsedTime = timestamp - m_dwStartTime;
    CLCDCollection::OnUpdate(timestamp);
}

void CLCDManager::SetExpiration(DWORD milliseconds)
{
    m_dwStartTime = GetTickCount();
    m_dwElapsedTime = 0;
    m_dwExpirationTime = milliseconds;
}

BOOL CLCDManager::HasExpired()
{
    return (!m_dwStartTime || (m_dwElapsedTime > m_dwExpirationTime));
}

void CLCDManager::OnLCDButtonDown(int)
{
}

void CLCDManager::OnLCDButtonUp(int)
{
}
