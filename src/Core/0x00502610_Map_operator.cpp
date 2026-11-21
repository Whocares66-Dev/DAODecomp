#include <new>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> struct vector {
    vector(unsigned int count);
    int pad[4];
    ~vector() throw();
};
template<> struct vector<void*> {
    void _Tidy() throw();
    int pad[4];
};
template<class T> inline vector<T>::~vector() throw() { ((vector<void*>*)this)->_Tidy(); }
}
namespace Math {

struct Vector4f { float x, y, z, w; };
}
namespace ECBase {
template<class T> struct ECDynArray {
    ECDynArray(const std::vector<Math::Vector4f>& source);
    ~ECDynArray() throw() { ((std::vector<void*>*)this)->_Tidy(); }
    int pad[4];
};
}

struct Map;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct _Tree {
    struct const_iterator {
        ::Map* tree;
        void* node;
    };
};
template<class K, class V> struct _Tmap_traits {};
}

struct Map {
    struct Pair {
        unsigned key;
        ECBase::ECDynArray<Math::VectorUA4f> value;
        Pair(const unsigned& k, const std::vector<Math::Vector4f>& v) : key(k), value(v) {}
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
    typedef std::_Tree<std::_Tmap_traits<unsigned, int>>::const_iterator TreeIter;
    int unk0;
    Node* head;
    TreeIter insert(TreeIter hint, const Pair& kv);
    void* operator[](unsigned int* key);
    __forceinline TreeIter lower_bound(const unsigned* key)
    {
        Node* x = head->_Parent;
        Node* y = head;
        while (!x->_Isnil) {
            if (x->_Key < *key) {
                x = x->_Right;
            } else {
                y = x;
                x = x->_Left;
            }
        }
        TreeIter r;
        r.tree = this;
        r.node = y;
        return r;
    }
};

// FUNCTION: 0x00502610
void* Map::operator[](unsigned int* key)
{
    TreeIter it = lower_bound(key);
    if (it.node == head || *key < ((Node*)it.node)->_Key) {
        it = insert(it, Pair(*key, std::vector<Math::Vector4f>(0)));
    }
    if (it.tree == 0)
        _invalid_parameter_noinfo();
    if (it.node == ((Map*)it.tree)->head)
        _invalid_parameter_noinfo();
    return (char*)it.node + 0x10;
}
