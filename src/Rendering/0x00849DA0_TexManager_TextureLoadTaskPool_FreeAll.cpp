namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    ~vector();
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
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

// FUNCTION: 0x00849DA0
void TexManager::TextureLoadTaskPool::FreeAll()
{
    for (unsigned int i = 0; i < (unsigned int)unk20; ++i) {
        void** ptr;
        if (i < freeList.size()) {
            ptr = (void**)(freeList.first + i);
        } else {
            ptr = &std::vector<void*>::s_default;
        }
        Free(ptr);
    }
    unk20 = 0;
}
