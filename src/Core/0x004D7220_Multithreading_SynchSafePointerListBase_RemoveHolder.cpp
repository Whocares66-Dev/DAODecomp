namespace ECBase {
template <class T>
class ECDynArray {
public:
    int pad[4];
    void RemoveAt(unsigned int index);
};
}

namespace Core {
class Core {
public:
    void GetVectorRange(void* outBegin, void* outEnd);
};
}

namespace Multithreading {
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
    virtual bool IsUnreferenced();
    ECBase::ECDynArray<unsigned int> holders;
    unsigned int strongCount;
    int mutexPad[4];
    void RemoveHolder(unsigned int id, bool flag);
};
}

// FUNCTION: 0x004D7220
void Multithreading::SynchSafePointerListBase::RemoveHolder(unsigned int id, bool flag)
{
    ScopedLock lock(&mutexPad, false);
    lock.Lock(-1);
    unsigned int* begin;
    unsigned int* end;
    reinterpret_cast<Core::Core*>(&holders)->GetVectorRange(&begin, &end);
    for (unsigned int* p = begin; p < end; ++p) {
        if (*p == id) {
            holders.RemoveAt((unsigned int)(p - begin));
            break;
        }
    }
    if (strongCount != 0) {
        if (!flag) {
            --strongCount;
        }
        if (strongCount == 0) {
            lock.Unlock();
            SynchSafeDeleteQueue::Get()->Add(this);
        } else {
            lock.Unlock();
        }
    }
}
