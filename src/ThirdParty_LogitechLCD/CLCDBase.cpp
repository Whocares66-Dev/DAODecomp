// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDBase.h"

// FUNCTION: 0x0041F060
BOOL CLCDBase::IsVisible()
{
    return m_bVisible;
}

// FUNCTION: 0x00423EF0
void CLCDBase::Show(BOOL bShow)
{
    m_bVisible = bShow;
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

CLCDBase::CLCDBase()
{
    m_Size.cx = 0;
    m_Size.cy = 0;
    m_Origin.x = 0;
    m_Origin.y = 0;
    m_bVisible = TRUE;
    m_bInverted = FALSE;
    ZeroMemory(&m_ptLogical, sizeof(m_ptLogical));
    ZeroMemory(&m_sizeLogical, sizeof(m_sizeLogical));
    m_nBkMode = TRANSPARENT;
    m_objectType = LG_UNKNOWN;
}

CLCDBase::~CLCDBase()
{
}

HRESULT CLCDBase::Initialize()
{
    return S_OK;
}

void CLCDBase::Shutdown()
{
}

void CLCDBase::SetOrigin(POINT pt)
{
    m_Origin = pt;
}

void CLCDBase::SetOrigin(int nX, int nY)
{
    POINT pt = {nX, nY};
    SetOrigin(pt);
}

POINT &CLCDBase::GetOrigin()
{
    return m_Origin;
}

void CLCDBase::SetSize(SIZE &size)
{
    m_Size = size;
    SetLogicalSize(m_Size);
}

void CLCDBase::SetSize(int nCX, int nCY)
{
    SIZE size = {nCX, nCY};
    SetSize(size);
}

SIZE &CLCDBase::GetSize()
{
    return m_Size;
}

void CLCDBase::ResetUpdate()
{
}

void CLCDBase::SetLogicalOrigin(POINT &pt)
{
    m_ptLogical = pt;
}

void CLCDBase::SetLogicalOrigin(int nX, int nY)
{
    m_ptLogical.x = nX;
    m_ptLogical.y = nY;
}

void CLCDBase::SetLogicalSize(SIZE &size)
{
    m_sizeLogical = size;
}

void CLCDBase::SetLogicalSize(int nCX, int nCY)
{
    m_sizeLogical.cx = nCX;
    m_sizeLogical.cy = nCY;
}

SIZE &CLCDBase::GetLogicalSize()
{
    return m_sizeLogical;
}

int CLCDBase::GetBackgroundMode()
{
    return m_nBkMode;
}

const LGObjectType CLCDBase::GetObjectType()
{
    return m_objectType;
}

void CLCDBase::SetObjectType(LGObjectType type)
{
    m_objectType = type;
}

void CLCDBase::OnUpdate(DWORD)
{
}
