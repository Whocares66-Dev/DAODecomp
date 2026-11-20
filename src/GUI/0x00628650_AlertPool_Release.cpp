class Alert {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10(int flags);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T& Get(unsigned int i) {
        if (i < size()) return (*this)[i];
        return s_default;
    }
};
}

namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};

class Mutex {
public:
    int pad[8];
};
}

class Core {
public:
    template <class T>
    int VectorIndexOf(T* value);
};

class AlertPool {
public:
    int pad0[4];
    ECBase::ECDynArray<Alert*> items;
    int pad1;
    int count;
    Multithreading::Mutex mutex;
    void Release(void** alert);
};

// FUNCTION: 0x00628650
void AlertPool::Release(void** alert)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = ((Core*)&items)->VectorIndexOf<unsigned int>((unsigned int*)alert);
    if (idx == 0xffffffff)
        return;
    if (idx >= (unsigned int)count)
        return;
    ((Alert*)*alert)->vf10(0);
    count = count - 1;
    items.Get(idx) = items.Get(count);
    items.Get(count) = (Alert*)*alert;
    *alert = 0;
}
