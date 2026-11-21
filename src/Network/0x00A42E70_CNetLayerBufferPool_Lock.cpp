// Candidate for 0x00A42E70 CNetLayerBufferPool::Lock. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

class CNetLayerBufferPool {
public:
    int Lock();
private:
    int pad0[0x106];
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x00A42E70
int CNetLayerBufferPool::Lock() {
    mutex.Lock(-1);
    return 1;
}
