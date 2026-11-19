namespace Multithreading {
class Mutex {
public:
    int pad[8];
    bool Lock(int timeout);
    bool Unlock();
};
}

extern int DAT_00B58E2C;

class CNetLayerInternal {
public:
    char pad0[0x878];
    Multithreading::Mutex resolveMutex;
    char pad1[0xc9c - 0x878 - 0x20];
    int resolving;
    int resolveFinished;
    int resolveSucceeded;
    int PollResolveHost();
};

// FUNCTION: 0x00A43AB0
int CNetLayerInternal::PollResolveHost()
{
    resolveMutex.Lock(-1);
    int result;
    if (resolving == 0)
        result = 0;
    else if (resolveFinished == 0)
        result = DAT_00B58E2C;
    else
        result = resolveSucceeded;
    resolveMutex.Unlock();
    return result;
}
