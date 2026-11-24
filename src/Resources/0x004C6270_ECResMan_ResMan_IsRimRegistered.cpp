#include "ECBase/ECString.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace ECResMan {
struct RimEntry;
}

namespace stdext {
struct RimPair {
    int first;
    int second;
    char found;
};
template<class K, class V> class hash_map {
public:
    void find_pair(RimPair* out, ECBase::ECString* key);
private:
    int pad[10];
};
}

namespace Multithreading {

}

namespace ECResMan {
class ResMan {
public:
    bool IsRimRegistered(void* name);
private:
    int pad0[0x24];
    stdext::hash_map<ECBase::ECString, ECResMan::RimEntry> rimMap;
    int pad1[(0xe8 - 0x90 - sizeof(stdext::hash_map<ECBase::ECString, ECResMan::RimEntry>)) / 4];
    Multithreading::Mutex rimMutex;
};
}

// FUNCTION: 0x004C6270
bool ECResMan::ResMan::IsRimRegistered(void* name) {
    bool found = false;
    stdext::RimPair pair;
    ECBase::ECString lower;
    ECBase::ECString* s = (ECBase::ECString*)name;
    s->ToLowerAscii(lower);
    if (rimMutex.Lock(-1) == true) {
        rimMap.find_pair(&pair, &lower);
        if (pair.found == 1)
            found = true;
        rimMutex.Unlock();
    }
    return found;
}
