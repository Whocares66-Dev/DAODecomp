namespace std {
struct _Node {
    _Node* _Left;
    _Node* _Parent;
    _Node* _Right;
    char _Pad[0x2d - 12];
    unsigned char _Isnil;
};

template<class K, class V>
struct _Tree {
    _Tree() {
        _Head = _Buyheadnode();
        _Head->_Isnil = 1;
        _Head->_Parent = _Head;
        _Head->_Left = _Head;
        _Head->_Right = _Head;
        _Size = 0;
    }
    ~_Tree();
    static _Node* _Buyheadnode();
    int _Pad0;
    _Node* _Head;
    unsigned _Size;
};

struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

template<class K, class V>
struct Map {
    Map(float value);
    std::_Tree<K, V> map;
    std::wstring name;
    float defaultValue;
};

// FUNCTION: 0x00686080
template<class K, class V>
Map<K, V>::Map(float value)
{
    defaultValue = value;
}

template struct Map<std::wstring, float>;
