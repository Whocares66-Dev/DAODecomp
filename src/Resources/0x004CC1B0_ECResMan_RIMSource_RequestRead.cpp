#include "ECResMan/ResourceSource.h"  // verified class header (tools/adopt.py)
namespace ECResMan {


struct RIMSource : ResourceSource {
    bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
};
}

// FUNCTION: 0x004CC1B0
bool ECResMan::RIMSource::RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate)
{
    bool result = false;
    if (Lock(false)) {
        if (!closed && open) {
            result = true;
        }
        Unlock();
    }
    return result;
}
