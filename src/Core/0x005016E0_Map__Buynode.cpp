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
    Node* _Buynode(Node* left, Node* parent, Node* right, Pair* kv, bool color);
};

// FUNCTION: 0x005016E0
Map::Node* Map::_Buynode(Map::Node* left, Map::Node* parent, Map::Node* right, Map::Pair* kv, bool color)
{
    Node* node = (Node*)operator_new(0x24);
    try {
        new (node) Node(left, parent, right, *kv, color);
    } catch (...) {
        operator_delete(node);
        throw;
    }
    return node;
}
