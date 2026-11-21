#include <new>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace ECBase {
template<class T> struct ECDynArray {
    ECDynArray(const ECDynArray& source);
    ~ECDynArray();
    char pad[0x10];
};
}
namespace Math {

}

void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

struct Map {
    struct Pair {
        unsigned key;
        ECBase::ECDynArray<Math::VectorUA4f> value;
    };
    struct Node {
        Node* _Left;
        Node* _Parent;
        Node* _Right;
        unsigned _Key;
        ECBase::ECDynArray<Math::VectorUA4f> _Value;
        bool _Color;
        bool _Isnil;
        Node(Node* l, Node* p, Node* r, const Pair& kv, bool c)
            : _Left(l), _Parent(p), _Right(r), _Key(kv.key), _Value(kv.value) {
            _Color = c;
            _Isnil = false;
        }
    };
    int unk0;
    Node* head;
    unsigned size;
    Node* _Buynode(Node* left, Node* parent, Node* right, Pair* kv, bool color);
    void _Erase(Node* node);
    Node* _Copy_nodes(Node* node, Node* parent);
    void _Copy(Map* src);
};

// FUNCTION: 0x00501D00
void Map::_Copy(Map* src)
{
    Node* sh = src->head;
    Node* h = head;
    Node** rr = &sh->_Parent;
    h->_Parent = _Copy_nodes(*rr, h);
    Node* hd;
    Node* c;
    Node* p;
    unsigned sz = src->size;
    hd = head;
    size = sz;
    p = hd->_Parent;
    if (!p->_Isnil) {
        while (!p->_Left->_Isnil)
            p = p->_Left;
        hd->_Left = p;
        Node* h2 = head;
        p = h2->_Parent;
        while (!p->_Right->_Isnil)
            p = p->_Right;
        h2->_Right = p;
    } else {
        hd->_Left = hd;
        Node* h3 = head;
        h3->_Right = h3;
    }
}
