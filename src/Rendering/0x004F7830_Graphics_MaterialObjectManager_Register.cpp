#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std {
template<class K, class V> class _Tree {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
    };
    _Tree();
    ~_Tree();
    void _Erase(Node* node);
    int pad0;
    Node* head;
    unsigned int size;
};
template<class K, class V> struct map {
    void* operator[](void* key);
};
}

class RefHandle;

namespace Multithreading {


class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    bool Lock(int timeout);
    ~ScopedLock();
};

template<class T> class SynchSafePointer {
public:
    void MakeWeak();
};
}

class Stub {
public:
    void* GetDword_0x0();
    void* GetAddress_0x1C();
};

class ResourceHandle {
public:
    void operator=(void* object);
};

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialObjectManager : public IMemoryFootprint {
public:
    std::_Tree<int, RefHandle> IMemoryFootprint_data;
    int pad1[9];
    Multithreading::Mutex mutex;
    virtual ~MaterialObjectManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    void Register(void* object);
};
}

// FUNCTION: 0x004F7830
void Graphics::MaterialObjectManager::Register(void* object)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    void* name = ((Stub*)((Stub*)object)->GetDword_0x0())->GetAddress_0x1C();
    ResourceHandle* h = (ResourceHandle*)((std::map<int, RefHandle>*)&IMemoryFootprint_data)->operator[](name);
    h->operator=(object);
    void* p = ((std::map<int, RefHandle>*)&IMemoryFootprint_data)->operator[](name);
    ((Multithreading::SynchSafePointer<int>*)p)->MakeWeak();
}
