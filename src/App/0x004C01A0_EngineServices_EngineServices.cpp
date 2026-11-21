// Candidate for 0x004C01A0 EngineServices::~EngineServices.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "BuildVersion.h"  // verified class header (tools/adopt.py)
void operator delete(void* p);



class ECLog {
public:
    ~ECLog();
};

namespace ECFileAccess {
class Aliases {
public:
    void Clear();
};
}

class RandomGenerator {
public:
    ~RandomGenerator();
};

namespace Multithreading {

}

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

class NameSlot {
public:
    unsigned char pad0[8];
    std::wstring text;
};

class EngineServices {
public:
    ~EngineServices();
    BuildVersion* buildVersion;
    ECLog* log;
    RandomGenerator* random;
    unsigned char pad0C[0xc];
    ECFileAccess::Aliases* aliases;
    NameSlot* names[0x31];
    Multithreading::Mutex* mutex;
};

// FUNCTION: 0x004C01A0
EngineServices::~EngineServices()
{
    if (buildVersion != 0) {
        operator delete(buildVersion);
        buildVersion = 0;
    }
    ECLog* l = log;
    if (l != 0) {
        l->~ECLog();
        operator delete(l);
        log = 0;
    }
    ECFileAccess::Aliases* a = aliases;
    if (a != 0) {
        a->Clear();
        operator delete(a);
        aliases = 0;
    }
    for (int i = 0; i < 0x31; ++i) {
        NameSlot* w = names[i];
        if (w != 0) {
            w->text.~wstring();
            operator delete(w);
            names[i] = 0;
        }
    }
    RandomGenerator* r = random;
    if (r != 0) {
        r->~RandomGenerator();
        operator delete(r);
        random = 0;
    }
    Multithreading::Mutex* m = mutex;
    if (m != 0) {
        m->~Mutex();
        operator delete(m);
        mutex = 0;
    }
}
