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
    int pad[2];
};
}

class Core {
public:
    template<class T> unsigned int VectorIndexOf(T* value);
};

class VirtualTask {
public:
    virtual void Release(int flags);
};

namespace TexManager {
class TextureLoadTaskPool {
public:
    TextureLoadTaskPool(unsigned int initialCount);
    ~TextureLoadTaskPool();
    bool AddBlock(unsigned int count);
    void Free(void **ptr);
    void FreeAll();
    std::vector<void*> blocks;
    std::vector<void*> freeList;
    int unk20;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x00849C80
void TexManager::TextureLoadTaskPool::Free(void **ptr)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = ((Core*)&freeList)->VectorIndexOf<unsigned int>((unsigned int*)ptr);
    if (idx == 0xffffffff) {
        return;
    }
    if (idx >= (unsigned int)unk20) {
        return;
    }
    ((VirtualTask*)*ptr)->Release(0);
    unk20 = unk20 - 1;
    freeList[idx] = freeList[unk20];
    freeList[unk20] = *ptr;
    *ptr = 0;
    return;
}
