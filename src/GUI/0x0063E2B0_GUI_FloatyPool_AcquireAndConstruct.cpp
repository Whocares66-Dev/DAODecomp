#include "GUI/FloatyPool.h"
#include <new>
#include "OffscreenIndicatorFloaty.h"  // verified class header (tools/adopt.py)





namespace GUI {

template class FloatyPool<OffscreenIndicatorFloaty>;
}

// FUNCTION: 0x0063E2B0
template <>
OffscreenIndicatorFloaty* GUI::FloatyPool<OffscreenIndicatorFloaty>::AcquireAndConstruct()
{
    OffscreenIndicatorFloaty* p = Acquire();
    if (p != 0) {
        new (p) OffscreenIndicatorFloaty();
    }
    return p;
}
