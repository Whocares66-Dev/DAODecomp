namespace Multithreading {
struct Mutex {
    int pad[8];
};
struct ScopedLock {
    int pad[2];
    ScopedLock(Mutex* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

class TaskObj {
public:
    virtual void Free(int flags);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)((unk8 - unk4) >> 2); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(T*)(unk4 + n * 4);
    }
    void* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
    int pad0;
    int unk4;
    int unk8;
    int unkC;
    static T s_default;
};
}

struct Core {
    template<class T> int VectorIndexOf(T* value);
};

namespace ECResMan {
struct TaskPool {
    char pad0[0x10];
    std::vector<unsigned int> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;
    void Release(unsigned int* taskRef);
};
}

// FUNCTION: 0x004E9CB0
void ECResMan::TaskPool::Release(unsigned int* taskRef)
{
    Multithreading::ScopedLock lock(&mutex24, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)((Core*)&unk10)->VectorIndexOf<unsigned int>(taskRef);
    if (idx == 0xffffffff) {
        return;
    }
    if (idx >= unk20) {
        return;
    }
    ((TaskObj*)*taskRef)->Free(0);
    unk20 = unk20 - 1;
    *(unsigned int*)unk10.At(idx) = *(unsigned int*)unk10.At(unk20);
    *(unsigned int*)unk10.At(unk20) = *taskRef;
    *taskRef = 0;
}
