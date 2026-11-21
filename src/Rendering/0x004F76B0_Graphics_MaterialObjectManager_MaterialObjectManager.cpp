#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    SynchSafePointer(const SynchSafePointer& other);
    int pad[2];
};


}

namespace std {
template<class K, class V> class _Tree {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
    };
    _Tree(Multithreading::SynchSafePointer<int> sp);
    ~_Tree();
    void _Erase(Node* node);
    int pad0;
    Node* head;
    unsigned int size;
};
}

class RefHandle;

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
    MaterialObjectManager();
    virtual ~MaterialObjectManager();
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

// FUNCTION: 0x004F76B0
Graphics::MaterialObjectManager::MaterialObjectManager()
    : IMemoryFootprint_data(Multithreading::SynchSafePointer<int>(0)), mutex(true, 0)
{
}
