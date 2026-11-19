// Candidate for 0x0084A740 TexManager::TextureLoadTaskPool::TextureLoadTaskPool.

namespace std {
template<class T> struct vector {
    vector(unsigned int n = 0);
    ~vector();
    int pad[4];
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
    std::vector<void*> blocks;
    std::vector<unsigned int> freeList;
    int unk20;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x0084A740
TexManager::TextureLoadTaskPool::TextureLoadTaskPool(unsigned int initialCount) : unk20(0)
{
    if (initialCount > 0) {
        AddBlock(initialCount);
    }
}
