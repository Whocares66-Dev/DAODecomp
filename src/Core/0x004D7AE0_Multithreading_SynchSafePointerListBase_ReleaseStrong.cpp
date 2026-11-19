namespace std {
template <class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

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

class SynchSafeDeleteQueue {
public:
    static SynchSafeDeleteQueue* Get();
    void Add(void* p);
};

class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced() const;
    int pad0[4];
    unsigned int strongCount;
    Mutex mutex;
    unsigned int ReleaseStrong();
};
}

// FUNCTION: 0x004D7AE0
unsigned int Multithreading::SynchSafePointerListBase::ReleaseStrong()
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    --strongCount;
    unsigned int result = strongCount;
    if (strongCount == 0) {
        SynchSafeDeleteQueue::Get()->Add(this);
        lock.Unlock();
        return 0;
    }
    lock.Unlock();
    return result;
}
