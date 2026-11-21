#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECResMan {
class ResourceSource {
public:
    bool Lock(bool block);
    bool Unlock();
    void RemoveReference();
private:
    int pad0[0x19];
    int refCount;
    int unk68;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004E65D0
void ECResMan::ResourceSource::RemoveReference() {
    if (Lock(false)) {
        if (refCount > 0) {
            refCount = refCount - 1;
        }
        Unlock();
    }
}
