extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[8];
};

class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
    int pad[2];
};
}

namespace std {
template<class T> class vector {
public:
    unsigned int size() const { return unk4 == 0 ? 0 : (unsigned int)((unk8 - unk4) >> 2); }
    void ** at(unsigned int index);
    void** Peek(unsigned int index) {
        if (index < size()) {
            if (!(index < size())) _invalid_parameter_noinfo();
            return (void**)(unk4 + index * 4);
        }
        return (void**)&s_default;
    }
    int pad0;
    int unk4;
    int unk8;
    int pad1;
    static int s_default;
};
}

class PooledListNodePool {
public:
    int pad0[4];
    std::vector<int> freeList;
    int unk20;
    Multithreading::Mutex lock;
    void * AllocateSlot();
    bool Grow(unsigned int nodeCount);
};

// FUNCTION: 0x00A38290
void * PooledListNodePool::AllocateSlot()
{
    void* result = 0;
    Multithreading::ScopedLock sl(&lock, false);
    if (sl.Lock(-1)) {
        unsigned int count = freeList.size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = *freeList.Peek(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = *freeList.at(idx);
            }
        }
        sl.Unlock();
    }
    return result;
}
