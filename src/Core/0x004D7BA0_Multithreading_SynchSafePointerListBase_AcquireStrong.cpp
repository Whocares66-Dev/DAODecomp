namespace Multithreading {
class Mutex {
public:
    ~Mutex();
};

class ScopedLock {
public:
    int pad0[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
};

class SynchSafePointerListBase {
public:
    int pad0[5];
    unsigned int strongCount;
    Mutex mutex;
    unsigned int AcquireStrong();
};
}

// FUNCTION: 0x004D7BA0
unsigned int Multithreading::SynchSafePointerListBase::AcquireStrong()
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    ++strongCount;
    unsigned int result = strongCount;
    lock.Unlock();
    return result;
}
