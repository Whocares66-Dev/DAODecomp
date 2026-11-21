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

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
};
}

namespace Multithreading {


class ResourceHandleBase {
public:
    void* target;
    char weak;
    void operator=(const ResourceHandleBase* o);
};

template<class T> class SynchSafePointer : public ResourceHandleBase {
public:
    __forceinline void assign(const SynchSafePointer& o) { ResourceHandleBase::operator=(&o); }
    __forceinline ~SynchSafePointer() { Release(); }
    void Release();
    void CommitReference();
};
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
    Multithreading::SynchSafePointer<int> Find(void* name);
    Multithreading::SynchSafePointer<int> Load(void* name);
    void Register(void* object);
    static int* GetDefaultMaterialName();
    Multithreading::SynchSafePointer<int> GetObject(void* name);
};
}

// FUNCTION: 0x004F78E0
Multithreading::SynchSafePointer<int> Graphics::MaterialObjectManager::GetObject(void* name)
{
    Multithreading::SynchSafePointer<int> result = Find(name);
    if (result.target == 0) {
        result.assign(Load(name));
        if (result.target != 0) {
            Register(&result);
        }
        if (result.target == 0) {
            int* other = GetDefaultMaterialName();
            if (!((ECBase::ECString*)name)->EqualsNoCase((ECBase::ECString*)other)) {
                result.assign(GetObject(other));
            }
            if (result.target == 0) {
                goto done;
            }
        }
    }
    result.CommitReference();
done:
    return result;
}
