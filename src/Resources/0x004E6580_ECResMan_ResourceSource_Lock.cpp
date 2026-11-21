#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECResMan {
class ResourceSource {
public:
    bool Lock(bool block);
private:
    int pad0[0x1b];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004E6580
bool ECResMan::ResourceSource::Lock(bool block) {
    return mutex.Lock(block ? 0 : -1) != 0;
}
