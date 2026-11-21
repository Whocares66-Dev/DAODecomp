#pragma once
#include <windows.h>
namespace std {
struct _Node {
    _Node* _Left; _Node* _Parent; _Node* _Right;
    int _Pad[2]; unsigned char _Color; unsigned char _Isnil;
};
template<class K, class V> struct _Tree {
    _Node* _Buynode();
    struct iterator {
        iterator(_Node* p, const _Tree* c) : _Mycont(c), _Ptr(p) {}
        const _Tree* _Mycont; _Node* _Ptr;
    };
    iterator begin() { return iterator(_Head->_Left, this); }
    iterator end() { return iterator(_Head, this); }
    iterator erase(iterator first, iterator last);

    void _Tidy() {
        erase(begin(), end());
        operator delete(_Head);
        _Head = 0;
        _Size = 0;
    }
    int _Pad0; _Node* _Head; unsigned _Size;
};
}
namespace Core { struct PointerArray { void Free() throw(); }; }
template<class K, class V> struct Map {
    ~Map();
    Map() {
        map._Head = map._Buynode();
        map._Head->_Isnil = 1;
        map._Head->_Parent = map._Head;
        map._Head->_Left = map._Head;
        map._Head->_Right = map._Head;
        map._Size = 0;
        defaultValue = 0;
    }
    std::_Tree<K, V> map;
    int defaultValue_pad;
    int defaultValue;
};
template<class T> struct FixedArray {
    FixedArray(unsigned int count);
    ~FixedArray() throw() { ((Core::PointerArray*)this)->Free(); }
    T* _Data;
    unsigned int _Count;
};
namespace CSpeedTreeRT { struct SGeometry {
    SGeometry(); ~SGeometry(); char _Bytes[0x198];
}; }
namespace GraphicsStructures { namespace SpeedTreeModel {
class KindGeometry {
public:
    KindGeometry(); ~KindGeometry();
    void* vertexElements;
    unsigned int vertexSize;
    unsigned int vertexCount;
    Map<int, int> elementKinds;
    FixedArray<unsigned int> indices;
    CSpeedTreeRT::SGeometry sdkGeometry;
};
} }



