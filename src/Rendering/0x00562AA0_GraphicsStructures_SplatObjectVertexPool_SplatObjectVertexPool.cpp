#include <xmemory>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace std {
template<class K, class V> struct _Tmap_traits;

template<class Traits> struct _Tree {
    struct _Node {
        _Node* left;
        _Node* parent;
        _Node* right;
    };
    struct iterator {
        const _Tree* container;
        _Node* node;
    };

    std::allocator<_Node> nodeAllocator;
    std::allocator<_Node*> linkAllocator;
    _Node* head;
    unsigned int size;
    iterator erase(iterator first, iterator last);

    __forceinline iterator begin() {
        iterator it = {this, head->left};
        return it;
    }
    __forceinline iterator end() {
        iterator it = {this, head};
        return it;
    }
    __forceinline ~_Tree() {
        erase(begin(), end());
        linkAllocator.destroy(&head->left);
        linkAllocator.destroy(&head->parent);
        linkAllocator.destroy(&head->right);
        nodeAllocator.deallocate(head, 1);
        head = 0;
        size = 0;
    }
};

template<class K, class V> struct map : _Tree<_Tmap_traits<K, V> > {};
}
namespace Multithreading {

}

namespace GraphicsStructures {
class VertexPool {
public:
    virtual ~VertexPool();
    virtual void Lock() = 0;
    virtual bool Unlock() = 0;
    Multithreading::Mutex mutex;
    unsigned int unk24, unk28, unk2C, unk30;
};

class SplatObjectVertexPool : public VertexPool {
public:
    virtual ~SplatObjectVertexPool();
    virtual void Lock();
    virtual bool Unlock();
private:
    unsigned int unk34, unk38, unk3C, unk40, unk44, unk48;
    std::map<unsigned int, void*> unk4C;
    unsigned int unk58, unk5C, unk60;
    unsigned char* unk64;
};
}

// FUNCTION: 0x00562AA0
GraphicsStructures::SplatObjectVertexPool::~SplatObjectVertexPool()
{
    delete[] unk64;
}
