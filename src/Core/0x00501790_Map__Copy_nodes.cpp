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
    Node* _Buynode(Node* left, Node* parent, Node* right, Pair* kv, bool color);
    void _Erase(Node* node);
    Node* _Copy_nodes(Node* node, Node* parent);
};

// FUNCTION: 0x00501790
Map::Node* Map::_Copy_nodes(Map::Node* node, Map::Node* parent)
{
    Node* result = head;
    if (!node->_Isnil) {
        Node* n = _Buynode(head, parent, head, (Pair*)&node->_Key, node->_Color);
        if (result->_Isnil)
            result = n;
        try {
            n->_Left = _Copy_nodes(node->_Left, n);
            n->_Right = _Copy_nodes(node->_Right, n);
        } catch (...) {
            _Erase(result);
            throw;
        }
    }
    return result;
}
