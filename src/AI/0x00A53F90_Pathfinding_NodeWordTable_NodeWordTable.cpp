namespace std {
struct _Tree_node {
    _Tree_node* _Left;
    _Tree_node* _Parent;
    _Tree_node* _Right;
    int _Myval[2];
    char _Color;
    char _Isnil;
};
struct _Tree {
    int _Alval;
    _Tree_node* _Myhead;
    unsigned int _Mysize;
    _Tree_node* _Buynode();
    _Tree()
    {
        _Myhead = _Buynode();
        _Myhead->_Isnil = 1;
        _Myhead->_Parent = _Myhead;
        _Myhead->_Left = _Myhead;
        _Myhead->_Right = _Myhead;
        _Mysize = 0;
    }
    ~_Tree();
};
template<class T> struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector() { _Buy(0); }
    static void _Xlen();
    T* allocate(unsigned int n);
    unsigned int max_size() const { return 0x3fffffff; }
    bool _Buy(unsigned int _Capacity)
    {
        _Myfirst = 0;
        _Mylast = 0;
        _Myend = 0;
        if (_Capacity == 0)
            return false;
        else if (max_size() < _Capacity)
            _Xlen();
        else {
            _Myfirst = allocate(_Capacity);
            _Mylast = _Myfirst;
            _Myend = _Myfirst + _Capacity;
        }
        return true;
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Pathfinding {
class NodeWordTable {
public:
    std::_Tree words;
    std::vector<unsigned int> blocks;
    unsigned int gridWidthWords;
    int unk20;
    NodeWordTable();
    ~NodeWordTable();
};
}

// FUNCTION: 0x00A53F90
Pathfinding::NodeWordTable::NodeWordTable()
{
    gridWidthWords = 0;
    unk20 = 0;
}
