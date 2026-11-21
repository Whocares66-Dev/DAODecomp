// Candidate for 0x004E65A0 ECResMan::ResourceSource::Unlock. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECResMan {
class ResourceSource {
public:
    bool Unlock();
private:
    int pad0[0x1b];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004E65A0
bool ECResMan::ResourceSource::Unlock() {
    return mutex.Unlock() != 0;
}
