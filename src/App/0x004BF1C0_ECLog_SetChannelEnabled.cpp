#include <string.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace Multithreading {

}

class ECLog {
public:
    void SetChannelEnabled(unsigned short channel, bool enabled);
    char pad0[0x848];
    unsigned char channelEnabled[0x30];
    char pad1[0x880 - 0x878];
    Multithreading::Mutex* lock;
};

// FUNCTION: 0x004BF1C0
void ECLog::SetChannelEnabled(unsigned short channel, bool enabled)
{
    lock->Lock(-1);
    if (channel <= 0x2f) {
        channelEnabled[(short)channel] = enabled;
    }
    else if (channel == 0x30) {
        memset(channelEnabled, enabled, 0x30);
    }
    channelEnabled[1] = 1;
    lock->Unlock();
}
