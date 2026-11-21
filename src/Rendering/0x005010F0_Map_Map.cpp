#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace std {
struct _Node {
    _Node* _Left;
    _Node* _Parent;
    _Node* _Right;
    int _Pad[5];
    unsigned char _Color;
    unsigned char _Isnil;
};

template<class K, class V>
struct _Tree {
    _Tree() {
        _Head = _Buynode();
        _Head->_Isnil = 1;
        _Head->_Parent = _Head;
        _Head->_Left = _Head;
        _Head->_Right = _Head;
        _Size = 0;
    }
    ~_Tree();
    _Node* _Buynode();
    int _Pad0;
    _Node* _Head;
    unsigned _Size;
};
}

struct Map {
    Map(float default_x, float default_y, float default_z, float default_w);
    std::_Tree<unsigned int, Math::VectorUA4f> map;
    int pad0[1];
    int defaultValue[4];
};

// FUNCTION: 0x005010F0
Map::Map(float default_x, float default_y, float default_z, float default_w)
{
    ((Math::VectorUA4f*)defaultValue)->Math::VectorUA4f::VectorUA4f(&default_x);
}
