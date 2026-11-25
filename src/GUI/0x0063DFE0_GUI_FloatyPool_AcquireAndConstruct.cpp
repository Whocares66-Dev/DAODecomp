#include "GUI/FloatyPool.h"
#include <new>
#include "MessageFloaty.h"  // verified class header (tools/adopt.py)



namespace GUI {


// FUNCTION: 0x0063DFE0
template <>
MessageFloaty* FloatyPool<MessageFloaty>::AcquireAndConstruct()
{
    MessageFloaty* p = Acquire();
    if (p != 0) {
        new (p) MessageFloaty();
    }
    return p;
}

}
