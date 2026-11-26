#include <map>
#include <string>
#include <utility>
#include <new>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"

typedef std::map<std::wstring, std::wstring> WMap;

struct FindResult {
    WMap::iterator it;
    bool found;
};

struct WMapEx : WMap {
    FindResult* find_pair(FindResult* out, const std::wstring& key);
};

namespace Math {

}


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

// From src/Core/0x004FF0E0_Map_Find.cpp
// FUNCTION: 0x004FF0E0
FindResult* WMapEx::find_pair(FindResult* out, const std::wstring& key)
{
    *(int*)&out->it = 0;
    ((int*)&out->it)[1] = 0;
    out->found = false;
    WMap::iterator i = find(key);
    if (i != end()) {
        out->found = true;
        out->it = i;
    }
    return out;
}

// From src/Core/0x005016E0_Map__Buynode.cpp
// FUNCTION: 0x005016E0
Map::Node* Map::_Buynode(Map::Node* left, Map::Node* parent, Map::Node* right, Map::Pair* kv, bool color)
{
    Node* node = (Node*)::operator new(0x24);
    try {
        new (node) Node(left, parent, right, *kv, color);
    } catch (...) {
        ::operator delete(node);
        throw;
    }
    return node;
}
