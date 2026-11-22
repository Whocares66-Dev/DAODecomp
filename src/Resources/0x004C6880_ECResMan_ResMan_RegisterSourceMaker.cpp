#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    bool RegisterSourceMaker(int kind, void* maker);
    void** MapFindValue(const unsigned* key);
    void FUN_004DB640(void* out, const void* key);
private:
    int pad0[0x17];
    Multithreading::Mutex mutex;
    int mapStorage[4];
};
}

struct SourceMakerEntry {
    unsigned kind;
    void* maker;
};

// FUNCTION: 0x004C6880
bool ECResMan::ResMan::RegisterSourceMaker(int kind, void* maker) {
    bool result = false;
    if (Lock(0) == true) {
        void** found = ((ResMan*)&mapStorage)->MapFindValue((const unsigned*)&kind);
        if (*found == 0) {
            int local_out[3];
            SourceMakerEntry entry;
            entry.kind = kind;
            entry.maker = maker;
            ((ResMan*)&mapStorage)->FUN_004DB640(local_out, &entry);
            result = true;
        }
        Unlock();
    }
    return result;
}
