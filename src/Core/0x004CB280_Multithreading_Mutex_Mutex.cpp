// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4 only from 1 reference problem). Code is the plain Windows API call InitializeCriticalSectionAndSpinCount(this,100); if(ret){recursive=..; lockCount=0;}. Name check wants 'kernel32.dll!InitializeCriticalSectionAndSpinCount' which is not a legal C++ identifier; the plain SDK name is the truthful one. NAME/tool: 0x00ADA11C import name format cannot be declared truthfully in C++; likely a checker quirk for imports.
// Candidate for 0x004CB280 Multithreading::Mutex::Mutex.

#include <windows.h>

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    char criticalSection[0x18];
    unsigned int lockCount;
    unsigned char recursive;
};
}

// FUNCTION: 0x004CB280
Multithreading::Mutex::Mutex(bool recursive, int unused)
{
    if (InitializeCriticalSectionAndSpinCount((LPCRITICAL_SECTION)this, 100)) {
        this->recursive = recursive;
        this->lockCount = 0;
    }
}
