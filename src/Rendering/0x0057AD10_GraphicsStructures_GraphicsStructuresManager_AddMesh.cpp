namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
private:
    int pad[2];
};

template<class T>
class SynchSafePointer {
public:
    void MakeWeak();
};
}

namespace std {
template<class T>
class vector {
public:
    void push_back(void* value);
    void* VectorBackOrDefault();
private:
    int pad[4];
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    void AddMesh(void* handle);
private:
    int pad0[0x58 / 4];
    std::vector<int> list;
    int pad1[(0x88 - 0x58 - 16) / 4];
    int mutexArea[1];
};
}

// FUNCTION: 0x0057AD10
void GraphicsStructures::GraphicsStructuresManager::AddMesh(void* handle)
{
    Multithreading::ScopedLock lock(&mutexArea, false);
    lock.Lock(-1);
    list.push_back(handle);
    Multithreading::SynchSafePointer<int>* p = (Multithreading::SynchSafePointer<int>*)list.VectorBackOrDefault();
    p->MakeWeak();
}
