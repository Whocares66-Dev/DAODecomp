// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CEzLcd.h"

// Deletes each display object owned by the page.
// FUNCTION: 0x008982C0
CEzLcdPage::~CEzLcdPage()
{
    _ReadWriteBarrier();
    std::list<CLCDBase *>::iterator current = m_Objects.begin();
    while (current != m_Objects.end())
    {
        CLCDBase *object = *current;
        delete object;
        ++current;
    }
}
