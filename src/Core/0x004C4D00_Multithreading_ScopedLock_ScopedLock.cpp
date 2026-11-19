namespace Multithreading {

class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
};

class ScopedLock {
public:
    char unk0;
    Mutex* mutex;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};

}

// FUNCTION: 0x004C4D00
Multithreading::ScopedLock::ScopedLock(void* mutex, bool lockNow)
{
    unk0 = 0;
    this->mutex = (Multithreading::Mutex*)mutex;
    if (lockNow == true) {
        if (this->mutex->Lock(-1) == true) {
            unk0 = 1;
        }
    }
}
