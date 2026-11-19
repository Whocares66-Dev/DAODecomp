namespace Multithreading {
class ScopedLock {
public:
    int pad0[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

class Core {
public:
    template<class T> void VectorRemoveValue(T& value);
};

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    int pad0[0x78 / 4];
    Core vectorData;
    int pad1[(0x88 - 0x78 - 4) / 4];
    int mutex;
    void UnregisterObject(void* object);
};
}

// FUNCTION: 0x00575250
void GraphicsStructures::GraphicsStructuresManager::UnregisterObject(void* object)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    vectorData.VectorRemoveValue<void*>(object);
}
