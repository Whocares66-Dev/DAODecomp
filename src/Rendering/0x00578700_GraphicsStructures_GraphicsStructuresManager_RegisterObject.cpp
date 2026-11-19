namespace std {
template<class T> struct vector {
    int unk0, unk4, unk8, unkC;
    void push_back(const T& v);
};
}

namespace Multithreading {
class ScopedLock {
public:
    int unk0, unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    int pad0[0x78 / 4];
    std::vector<unsigned int> objects;
    int mutex[2];
    void RegisterObject(unsigned int object);
};
}

// FUNCTION: 0x00578700
void GraphicsStructures::GraphicsStructuresManager::RegisterObject(unsigned int object)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    objects.push_back(object);
}
