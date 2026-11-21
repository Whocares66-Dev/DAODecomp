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
}

class RefHandle;

namespace Multithreading {

}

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
};
}

// FUNCTION: 0x004F7730
Graphics::MaterialObjectManager::~MaterialObjectManager()
{
}
