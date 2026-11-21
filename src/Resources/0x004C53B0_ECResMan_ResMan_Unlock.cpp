// Candidate for 0x004C53B0 ECResMan::ResMan::Unlock. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECResMan {
class ResMan {
public:
    bool Unlock();
private:
    int pad0[0x17];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004C53B0
bool ECResMan::ResMan::Unlock() {
    return mutex.Unlock() ? true : false;
}
