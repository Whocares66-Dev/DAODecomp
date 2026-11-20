#include <intrin.h>
void* __cdecl operator_new(unsigned int size);

namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    ~vector();
    static T s_default;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    void push_back(const T& value);
    void resize(unsigned int newSize);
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
}

namespace TexManager {
class TextureLoadTaskPool {
public:
    TextureLoadTaskPool(unsigned int initialCount);
    ~TextureLoadTaskPool();
    bool AddBlock(unsigned int count);
    void Free(void **ptr);
    void FreeAll();
    std::vector<void*> blocks;
    std::vector<unsigned int> freeList;
    int unk20;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x0084A4D0
bool TexManager::TextureLoadTaskPool::AddBlock(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1) {
        n = 1;
    }
    unsigned char* block = (unsigned char*)operator_new(n * 0x48);
    if (block == 0) {
        return false;
    }
    reinterpret_cast<void*&>(count) = (void*)block;
    blocks.push_back(reinterpret_cast<void*&>(count));
    std::vector<unsigned int>& list = freeList;
    unsigned int idx = list.size();
    list.resize(idx + n);
    if (n > 0) {
    count = idx * 4;
    do {
        void** slot;
        if (list.first == 0 || idx >= list.size()) {
            slot = &std::vector<void*>::s_default;
        } else {
            slot = (void**)list.first;
            _ReadWriteBarrier();
            (char*&)slot += count;
        }
        _ReadWriteBarrier();
        count += 4;
        *slot = (void*)block;
        ++idx;
        block += 0x48;
        --n;
    } while (n != 0);
    }
    return true;
}



