// Candidate for 0x00A42E90 CNetLayerBufferPool::Unlock. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

class CNetLayerBufferPool {
public:
    int Unlock();
private:
    int pad0[0x106];
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x00A42E90
int CNetLayerBufferPool::Unlock() {
    mutex.Unlock();
    return 1;
}
