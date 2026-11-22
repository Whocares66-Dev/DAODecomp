#include <new>
#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace ECBase {
template<class T> struct ECDynArray {
    ECDynArray(const ECDynArray& source);
    ~ECDynArray();
    char pad[0x10];
};
}
typedef std::map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> >::_Mybase MapTree;
struct MapTreeTypes : MapTree {
    typedef _Nodeptr NodePtr;
};

template<> void MapTree::const_iterator::_Dec();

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
    };
    typedef MapTree::const_iterator TreeIter;
    struct PairIB {
        TreeIter first;
        bool second;
        PairIB() {}
        PairIB(const TreeIter& f, bool s) : first(f), second(s) {}
    };
    int unk0;
    Node* head;
    TreeIter* _Insert(TreeIter* where, bool left, Node* parent, const Pair* kv);
    PairIB insert(Pair* kv);
};

// FUNCTION: 0x00501E40
Map::PairIB Map::insert(Pair* kv)
{
    Map::Node* y = head;
    bool lc = true;
    Node* x = head->_Parent;
    if (!x->_Isnil) {
        do {
            y = x;
            lc = kv->key < y->_Key;
            x = lc ? y->_Left : y->_Right;
        } while (!x->_Isnil);
    }
    TreeIter it((MapTreeTypes::NodePtr)y, (const MapTree*)this);
    if (lc) {
        if (y == head->_Left) {
            TreeIter* r = _Insert(&it, true, y, kv);
            return PairIB(*r, true);
        }
        it._Dec();
    }
    if (((Node*)it._Mynode())->_Key < kv->key) {
        TreeIter* r = _Insert(&it, lc, y, kv);
        return PairIB(*r, true);
    }
    return PairIB(it, false);
}

