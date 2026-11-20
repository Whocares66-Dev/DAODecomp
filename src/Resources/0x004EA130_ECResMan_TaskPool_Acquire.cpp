namespace Multithreading {
class Mutex {
public:
    int pad[8];
    Mutex(bool recursive = false, int unused = 0);
    ~Mutex();
};

class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
class vector {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int index);
    T& Elem(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &Elem(index);
        }
        return &s_default;
    }
    int pad0;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
}

namespace ECResMan {
class TaskPool {
public:
    void* Acquire();
    bool Grow(unsigned int count);
    std::vector<unsigned int> unk00;
    std::vector<unsigned int> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x004EA130
void* ECResMan::TaskPool::Acquire()
{
    void* result = 0;
    Multithreading::ScopedLock lock(&mutex24, false);
    if (lock.Lock(-1)) {
        unsigned int count = unk10.size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = (void*)*unk10.At(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = (void*)unk10[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}
