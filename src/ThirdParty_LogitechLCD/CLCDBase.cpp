// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDBase.h"

// FUNCTION: 0x00423EF0
void CLCDBase::Show(BOOL bShow)
{
    m_bVisible = bShow;
}

// FUNCTION: 0x0041F060
BOOL CLCDBase::IsVisible()
{
    return m_bVisible;
}

// FUNCTION: 0x004F25A0
void CLCDBase::Invert(BOOL bEnable)
{
    m_bInverted = bEnable;
}

// FUNCTION: 0x004FE8F0
POINT &CLCDBase::GetLogicalOrigin()
{
    return m_ptLogical;
}

// FUNCTION: 0x005552B0
void CLCDBase::SetBackgroundMode(int nMode)
{
    m_nBkMode = nMode;
}

// FUNCTION: 0x00897DF0
int CLCDBase::GetWidth()
{
    return GetSize().cx;
}

// FUNCTION: 0x00897E00
int CLCDBase::GetHeight()
{
    return GetSize().cy;
}
