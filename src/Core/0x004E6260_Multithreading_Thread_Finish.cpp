namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
    int pad0[2];
};

struct Mutex {
    char pad0[0x29];
};

class Thread {
public:
    virtual ~Thread();
    virtual unsigned int Run();
    char pad0[0x24];
    Mutex mutex;             // +0x28
    unsigned char unk51;     // +0x51
    bool Finish();
};
}

// FUNCTION: 0x004E6260
bool Multithreading::Thread::Finish()
{
    Multithreading::ScopedLock lock(&mutex, false);
    while (!lock.Lock(-1))
        ;
    unk51 = 1;
    lock.Unlock();
    return true;
}
