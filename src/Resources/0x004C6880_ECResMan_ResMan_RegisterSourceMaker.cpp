#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Map.h"

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
    bool Unlock();
    bool RegisterSourceMaker(int kind, void* maker);
private:
    int pad0[0x17];
    Multithreading::Mutex mutex;
    Map<int, void*> sourceMakers;  // +0x7C, by resource kind (FindValue 0x0051F4F0, insert 0x004DB640)
};
}

// FUNCTION: 0x004C6880
bool ECResMan::ResMan::RegisterSourceMaker(int kind, void* maker) {
    bool result = false;
    if (Lock(0) == true) {
        if (sourceMakers.FindValue(kind) == 0) {
            sourceMakers.entries.insert(std::pair<const int, void*>(kind, maker));
            result = true;
        }
        Unlock();
    }
    return result;
}
