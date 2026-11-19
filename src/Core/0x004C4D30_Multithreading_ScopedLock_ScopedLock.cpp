// Candidate for 0x004C4D30 Multithreading::ScopedLock::~ScopedLock.

namespace Multithreading {

class Mutex {
public:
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

// FUNCTION: 0x004C4D30
Multithreading::ScopedLock::~ScopedLock()
{
    if (unk0 == 1) {
        while (!mutex->Unlock()) {
        }
    }
}
