// Candidate for 0x004C0050 EngineServices::EngineServices. Check: python tools/daocheck.py <this file>
#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "BuildVersion.h"  // verified class header (tools/adopt.py)
#include "RandomGenerator.h"  // verified class header (tools/adopt.py)

void NoOp();



class ECLog {
public:
    ECLog();
    unsigned char pad0[0x890];
};

namespace ECFileAccess {
class Aliases {
public:
    Aliases();
    void Clear();
    unsigned char pad0[4];
};
}


namespace Multithreading {

}


// Preserve the original allocation size while using the verified declaration.
inline void* operator new(size_t size, int extra) { return ::operator new(size + extra); }
inline void operator delete(void* storage, int) { ::operator delete(storage); }

class NameSlot {
public:
    unsigned char pad0[8];
    ECBase::ECString text;
};

class EngineServices {
public:
    EngineServices();
    ~EngineServices();
    void InitPerformanceFrequency();
    BuildVersion* buildVersion;
    ECLog* log;
    RandomGenerator* random;
    unsigned char pad0C[4];
    LARGE_INTEGER performanceFrequency;
    ECFileAccess::Aliases* aliases;
    NameSlot* names[0x31];
    Multithreading::Mutex* mutex;
    unsigned char byteE4;
};

// FUNCTION: 0x004C0050
EngineServices::EngineServices()
{
    NoOp();
    byteE4 = 0;
    log = new ECLog();
    buildVersion = new BuildVersion();
    InitPerformanceFrequency();
    aliases = new ECFileAccess::Aliases();
    for (int i = 0; i < 0x31; ++i) {
        names[i] = 0;
    }
    random = new (4) RandomGenerator();
    mutex = new Multithreading::Mutex(true, 0);
}
