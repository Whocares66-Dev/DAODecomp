extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    ~vector();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& at_unchecked(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T& operator[](unsigned int index) {
        if (index < size()) {
            return at_unchecked(index);
        }
        return s_default;
    }
    static T s_default;
    int head;
    T* first;
    T* last;
    T* end;
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive = false, int unused = 0);
    ~Mutex();
    int pad[2];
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

namespace TexManager {
class TextureLoadTaskPool {
public:
    bool AddBlock(unsigned int count);
    void* Alloc();
    std::vector<void*> blocks;
    std::vector<void*> freeList;
    unsigned int unk20;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x0084A580
void* TexManager::TextureLoadTaskPool::Alloc()
{
    void* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = freeList.size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = freeList[idx];
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (AddBlock(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = freeList[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}
