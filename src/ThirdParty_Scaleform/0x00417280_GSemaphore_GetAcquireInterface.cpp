#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

class GSemaphore {
public:
    int pad0[5];
    GAcquireInterface* GetAcquireInterface();
};

// FUNCTION: 0x00417280
GAcquireInterface* GSemaphore::GetAcquireInterface()
{
    if (this != 0) {
        return (GAcquireInterface*)((char*)this + 0x14);
    }
    return 0;
}
