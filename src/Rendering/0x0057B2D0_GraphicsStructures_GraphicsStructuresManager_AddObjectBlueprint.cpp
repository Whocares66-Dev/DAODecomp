namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};

class SynchSafePointer {
public:
    void MakeWeak();
};
}

namespace std {
template<class T>
class vector {
public:
    int pad[8];
    void push_back(T value);
    void* VectorBackOrDefault();
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    void AddObjectBlueprint(void* handle);
    int pad0[0x64 / 4];
    std::vector<void*> blueprints;
    int mutex88;
};
}

// FUNCTION: 0x0057B2D0
void GraphicsStructures::GraphicsStructuresManager::AddObjectBlueprint(void* handle)
{
    if (*(int*)handle != 0) {
        Multithreading::ScopedLock lock((void*)&this->mutex88, false);
        lock.Lock(-1);
        this->blueprints.push_back(handle);
        ((Multithreading::SynchSafePointer*)this->blueprints.VectorBackOrDefault())->MakeWeak();
    }
}
