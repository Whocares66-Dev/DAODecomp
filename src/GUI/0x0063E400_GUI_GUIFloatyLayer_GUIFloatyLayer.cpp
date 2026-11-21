#include <intrin.h>
namespace std {
template<class Traits> struct _Tree_nod {
    struct _Node {
        _Node* _Left;
        _Node* _Parent;
        _Node* _Right;
        unsigned int unkC;
        void* unk10;
        unsigned char _Color;
        unsigned char _Isnil;
    };
};
template<class T> struct _Tree {
    typedef typename _Tree_nod<T>::_Node _Node;
    int unk0; _Node* tree; int unk8; int unkC; int unk10; unsigned char unk14, unk15;
    _Node* _Buynode();
    __forceinline _Tree() {
        tree = _Buynode();
        tree->_Isnil = 1;
        tree->_Parent = tree;
        tree->_Left = tree;
        tree->_Right = tree;
        unk8 = 0;
        _ReadWriteBarrier();
        unk10 = 0;
        unk14 = 1;
        unk15 = 0;
    }
    ~_Tree();
};
template<class T> struct vector { int pad[4]; vector(unsigned int count = 0); void _Tidy(); ~vector() { _Tidy(); } };
}
namespace GUI {
class GUIFloatyLayer {
public:
    std::_Tree<void*> tree;
    int unk18, unk1C;
    std::vector<void*> v20;
    std::vector<float> v30;
    std::vector<unsigned int> v40;
    GUIFloatyLayer();
};
}
// FUNCTION: 0x0063E400
GUI::GUIFloatyLayer::GUIFloatyLayer() : unk18(0), unk1C(0) {}
