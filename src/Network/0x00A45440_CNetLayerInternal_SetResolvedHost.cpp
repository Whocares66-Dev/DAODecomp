#include <windows.h>
#include <string.h>

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    bool Lock(int timeout);
    bool Unlock();
};
}

namespace Network {
void FormatLastWinSockError();
}

class CNetLayerInternal {
public:
    char pad0[0x878];
    Multithreading::Mutex resolveMutex;
    char pad1[0xca0 - 0x878 - 0x20];
    int resolveFinished;
    int resolveSucceeded;
    unsigned int resolvedRecord[4];
    void SetResolvedHost(void* hostent);
};

// FUNCTION: 0x00A45440
void CNetLayerInternal::SetResolvedHost(void* hostent)
{
    resolveMutex.Lock(-1);
    resolveFinished = 1;
    if (hostent != 0) {
        resolveSucceeded = 1;
        memset(resolvedRecord, 0, sizeof(resolvedRecord));
        memcpy(&resolvedRecord[1], **(void***)((char*)hostent + 0xc), *(short*)((char*)hostent + 10));
        resolveMutex.Unlock();
        return;
    }
    resolveSucceeded = 0;
    Network::FormatLastWinSockError();
    resolveMutex.Unlock();
}
