#include <windows.h>

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    char pad0[0x18];
    unsigned int lockCount;
    unsigned char recursive;
};
}

// FUNCTION: 0x004CB2B0
bool Multithreading::Mutex::Lock(int timeout)
{
    if (TryEnterCriticalSection((LPCRITICAL_SECTION)this) == 0) {
        if (timeout != -1) {
            return false;
        }
        EnterCriticalSection((LPCRITICAL_SECTION)this);
    }
    if (recursive == 0 && lockCount > 0) {
        LeaveCriticalSection((LPCRITICAL_SECTION)this);
        return false;
    }
    lockCount = lockCount + 1;
    return true;
}
