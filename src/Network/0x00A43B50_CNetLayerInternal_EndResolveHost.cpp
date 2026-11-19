#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern "C" __declspec(dllimport) int __stdcall WSACancelAsyncRequest(void* hAsyncTaskHandle);

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    bool Lock(int timeout);
    bool Unlock();
};
}

class CNetLayerInternal {
public:
    char pad0[0x878];
    Multithreading::Mutex resolveMutex;
    void* resolveRequest;
    char pad1[0xc9c - 0x898 - 4];
    int resolving;
    int resolveFinished;
    int resolveSucceeded;
    void EndResolveHost();
};

// FUNCTION: 0x00A43B50
void CNetLayerInternal::EndResolveHost()
{
    resolveMutex.Lock(-1);
    if (resolveFinished == 0) {
        WSACancelAsyncRequest(resolveRequest);
    }
    resolving = 0;
    resolveFinished = 0;
    resolveSucceeded = 0;
    resolveMutex.Unlock();
}
