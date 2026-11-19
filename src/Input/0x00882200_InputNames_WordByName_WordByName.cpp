// Candidate for 0x00882200 InputNames::WordByName::WordByName.

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
template<class K> struct _Tree {
    void* _Head;
    unsigned int _Size;
    static void* _Buyheadnode();
    _Tree() {
        _Head = _Buyheadnode();
        *(unsigned char*)((char*)_Head + 0x2d) = 1;
        *(void**)((char*)_Head + 4) = _Head;
        *(void**)_Head = _Head;
        *(void**)((char*)_Head + 8) = _Head;
        _Size = 0;
    }
    ~_Tree();
};
}

namespace InputNames {
struct Value {
    unsigned int v;
    Value() : v(0) {}
};
class WordByName {
public:
    WordByName(unsigned int defaultValue);
    int unk0;
    std::_Tree<int> tree;
    std::wstring name;
    Value value;
};
}

// FUNCTION: 0x00882200
InputNames::WordByName::WordByName(unsigned int defaultValue)
{
    value.v = defaultValue;
}
