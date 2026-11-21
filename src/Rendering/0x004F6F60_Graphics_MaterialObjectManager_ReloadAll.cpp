#include <intrin.h>
#include "Graphics/IMemoryFootprint.h"
namespace Graphics { class MaterialObject; }
class RefHandle {
public:
    Graphics::MaterialObject* target;
    Graphics::MaterialObject* Get() const;
};

void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class K, class V> class _Tree {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        int unk0C[7];
        V value;
    };
    int pad0;
    Node* head;
    unsigned int size;
};

template<class T> class _Tree_const_iterator {
public:
    _Tree<int, RefHandle>* volatile _Mytree;
    _Tree<int, RefHandle>::Node* _Ptr;
    void _Inc();
};
}


namespace Graphics {
class MaterialObject {
public:
    void Load();
};

class MaterialObjectManager : public IMemoryFootprint {
public:
    std::_Tree<int, RefHandle> IMemoryFootprint_data;
    char pad_0010[0x1c];
    RefHandle unk2C;
    void ReloadAll();
};
}

typedef std::_Tree<int, RefHandle> MaterialTree;

struct ReloadState : public std::_Tree_const_iterator<int> {
    bool flag;
};

// FUNCTION: 0x004F6F60
void Graphics::MaterialObjectManager::ReloadAll()
{
    MaterialTree* t = &this->IMemoryFootprint_data;
    ReloadState it;
    it._Mytree = 0;
    it._Ptr = 0;
    if (t->size != 0) {
        MaterialTree::Node* b = t->head->left;
        MaterialTree* m = &IMemoryFootprint_data;
        it._Mytree = m;
        it._Ptr = b;
        it.flag = true;
        for (;;) {
            RefHandle* p;
            _ReadWriteBarrier();
            if (it.flag) {
                if (m == 0) _invalid_parameter_noinfo();
                if (b == m->head) _invalid_parameter_noinfo();
                p = &b->value;
            } else {
                p = &this->unk2C;
            }
            if (p->target != 0) {
                p->Get()->Load();
            }
            if (!it.flag) break;
            it._Inc();
            m = it._Mytree;
            MaterialTree::Node* end = t->head;
            if (m == 0 || m != t) _invalid_parameter_noinfo();
            b = it._Ptr;
            if (b == end) break;
            if (!it.flag) break;
        }
    }
}
