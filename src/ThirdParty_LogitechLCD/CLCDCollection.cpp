// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDCollection.h"
#include "CLCDBase.h"
#include "CLCDGfx.h"
#include <windows.h>

// Stores the LCD object pointer into a list node's value when the node is not null (_Buynode 0x008998E0).
// FUNCTION: 0x00899830 std::allocator<CLCDBase *>::construct

// Allocates a list sentinel and points both links back to it.
// FUNCTION: 0x00899850 std::list<CLCDBase *>::_Buynode

// Allocates a list node and constructs its links and its LCD object pointer.
// FUNCTION: 0x008998E0 std::list<CLCDBase*>::_Buynode

// FUNCTION: 0x00899990
CLCDCollection::~CLCDCollection()
{
}

// FUNCTION: 0x00899CA0 CLCDCollection::CLCDCollection
CLCDCollection::CLCDCollection()
{
}

// FUNCTION: 0x00899DD0
BOOL CLCDCollection::AddObject(CLCDBase *object)
{
    m_Objects.push_back(object);
    return TRUE;
}

void CLCDCollection::OnDraw(CLCDGfx &rGfx)
{
    std::list<CLCDBase *>::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        CLCDBase *pObject = *it;
        if (!pObject->IsVisible())
        {
            ++it;
            continue;
        }

        HRGN hRgn =
            CreateRectRgn(pObject->GetOrigin().x, pObject->GetOrigin().y, pObject->GetOrigin().x + pObject->GetWidth(),
                          pObject->GetOrigin().y + pObject->GetHeight());
        SelectClipRgn(rGfx.GetHDC(), hRgn);
        DeleteObject(hRgn);

        POINT ptPrevViewportOrg = {0, 0};
        SetViewportOrgEx(rGfx.GetHDC(), pObject->GetOrigin().x, pObject->GetOrigin().y, &ptPrevViewportOrg);
        OffsetViewportOrgEx(rGfx.GetHDC(), pObject->GetLogicalOrigin().x, pObject->GetLogicalOrigin().y, NULL);

        pObject->OnDraw(rGfx);

        SelectClipRgn(rGfx.GetHDC(), NULL);
        SetViewportOrgEx(rGfx.GetHDC(), ptPrevViewportOrg.x, ptPrevViewportOrg.y, NULL);
        OffsetViewportOrgEx(rGfx.GetHDC(), 0, 0, NULL);

        ++it;
    }
}

void CLCDCollection::OnUpdate(DWORD dwTimestamp)
{
    std::list<CLCDBase *>::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        CLCDBase *pObject = *it;
        pObject->OnUpdate(dwTimestamp);
        ++it;
    }
}

void CLCDCollection::ResetUpdate()
{
    std::list<CLCDBase *>::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        CLCDBase *pObject = *it;
        pObject->ResetUpdate();
        ++it;
    }
}

void CLCDCollection::Show(BOOL bShow)
{
    std::list<CLCDBase *>::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        CLCDBase *pObject = *it;
        pObject->Show(bShow);
        ++it;
    }
    CLCDBase::Show(bShow);
}
