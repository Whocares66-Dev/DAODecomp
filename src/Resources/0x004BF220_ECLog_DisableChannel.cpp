// Candidate for 0x004BF220 ECLog::DisableChannel.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

class ECLog {
public:
    void SetChannelEnabled(unsigned short channel, bool enabled);
    void DisableChannel(unsigned short channel);
    char pad0[0x880];
    Multithreading::Mutex* lock;
};

// FUNCTION: 0x004BF220
void ECLog::DisableChannel(unsigned short channel)
{
    lock->Lock(-1);
    SetChannelEnabled(channel, false);
    lock->Unlock();
}
