#include "GraphicsStructures/ObjectNodeCrust.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T> struct vector {
    int proxy;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector(unsigned int n);
    void push_back(const T& x);
};
}

void* __cdecl operator_new(unsigned int size);

namespace GraphicsStructures {
class CrustHookMap {
public:
    struct Pair {
        unsigned int id;
        void* value;
        __forceinline Pair(unsigned int i, void* v) : id(i), value(v) {}
    };
    struct Result {
        int a;
        int b;
        bool c;
    };
    int unk0;
    void* head;
    int pad0[3];
    void* followedObject;
    template<class K, class V> __declspec(noinline) V* MapFindValue(const K& key)
    {
        if (key == (K)head)
            return (V*)&unk0;
        return (V*)&followedObject;
    }
    void AddNode(void* node);
    Result FUN_005195F0(const Pair& pair);
};
}

// FUNCTION: 0x00563450
void GraphicsStructures::CrustHookMap::AddNode(void* node)
{
    unsigned int hookId = ((ObjectNodeCrust*)node)->GetHookID();
    std::vector<void*>* nodes = *(std::vector<void*>**)MapFindValue<unsigned int, void*>(hookId);
    if (nodes == 0) {
        nodes = new std::vector<void*>(0);
        FUN_005195F0(Pair(hookId, nodes));
    }
    nodes->push_back(node);
}
