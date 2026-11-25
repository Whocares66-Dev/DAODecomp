// Candidate for 0x004C01A0 EngineServices::~EngineServices.

#include "ECLog.h"
#include "NameSlot.h"
#include "EngineServices.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "BuildVersion.h"  // verified class header (tools/adopt.py)
#include "RandomGenerator.h"  // verified class header (tools/adopt.py)
void operator delete(void* p);




namespace ECFileAccess {
class Aliases {
public:
    void Clear();
};
}



namespace Multithreading {

}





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
            w->text.~ECString();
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
