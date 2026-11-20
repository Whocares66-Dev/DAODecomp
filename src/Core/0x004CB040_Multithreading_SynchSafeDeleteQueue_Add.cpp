void __cdecl _invalid_parameter_noinfo();

namespace std {
template <class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    int unkC;
    void push_back(T const& v);
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    char pad[0x20];
};

class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
    int pad0[2];
};

class Disposable {
public:
    virtual void Dispose(int freeMemory);
};

class SynchSafeDeleteQueue {
public:
    std::vector<void*> queue;
    Mutex drainMutex;
    Mutex addMutex;
    unsigned char flag;
    void Add(void* p);
};
}

// FUNCTION: 0x004CB040
void Multithreading::SynchSafeDeleteQueue::Add(void* p)
{
    if (flag == 1) {
        if (p != 0) {
            ((Disposable*)p)->Dispose(1);
        }
    }
    else {
        ScopedLock lock(&addMutex, false);
        lock.Lock(-1);
        unsigned n = queue.size();
        unsigned i = 0;
        void* item = p;
        do {
            if (i >= n) {
                queue.push_back(p);
                break;
            }
        } while (queue[i++] != item);
        lock.Unlock();
    }
}
