namespace std {
template <class T>
struct vector {
    int pad[4];
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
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
    void Remove(void* p);
};

class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced() const;
    std::vector<unsigned int> holders;
    unsigned int strongCount;
    int mutexPad[4];
    void AddHolder(unsigned int id, bool flag);
};
}

__forceinline void PushHolder(std::vector<unsigned int>& v, unsigned int x) { v.push_back(x); }

// FUNCTION: 0x004F45B0
void Multithreading::SynchSafePointerListBase::AddHolder(unsigned int id, bool flag)
{
    ScopedLock lock(&mutexPad, false);
    lock.Lock(-1);
    PushHolder(holders, id);
    if (strongCount == 0) {
        if (flag) goto done;
        SynchSafeDeleteQueue::Get()->Remove(this);
    } else if (flag) {
        goto done;
    }
    ++strongCount;
done:
    lock.Unlock();
}
