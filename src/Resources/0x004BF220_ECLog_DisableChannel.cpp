// Candidate for 0x004BF220 ECLog::DisableChannel.

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
};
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
