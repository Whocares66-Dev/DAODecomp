#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
private:
    int pad0[0x17];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004C5390
bool ECResMan::ResMan::Lock(char tryOnly) {
    return mutex.Lock(tryOnly ? 0 : -1) ? true : false;
}
