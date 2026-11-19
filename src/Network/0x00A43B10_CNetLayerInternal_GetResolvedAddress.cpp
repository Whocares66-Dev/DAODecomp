namespace Multithreading {
class Mutex {
public:
    int Lock(int timeout);
    int Unlock();
    int unk[8];
};
}

class CNetLayerInternal {
public:
    char pad0[0x878];
    Multithreading::Mutex resolveMutex;
    char pad1[0xca0 - 0x878 - 0x20];
    int resolveFinished;
    int resolveSucceeded;
    int unkCA8;
    unsigned int resolvedAddress;
    void GetResolvedAddress(unsigned int* outAddress);
};

// FUNCTION: 0x00A43B10
void CNetLayerInternal::GetResolvedAddress(unsigned int* outAddress)
{
    resolveMutex.Lock(-1);
    if (resolveFinished == 1 && resolveSucceeded == 1) {
        *outAddress = resolvedAddress;
    }
    resolveMutex.Unlock();
}
