// Candidate for 0x0059D3B0 WStringMap<Gff4::FlatRef>::WStringMap. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
private:
    int pad[7];
};

template<class K, class V> struct map {
    V& operator[](const K&);
};

template<class T> class _Tree {
public:
    static void* _Buyheadnode();
};
}

namespace Gff4 {
struct FlatRef {
    unsigned a;
    unsigned b;
    unsigned c;
};
}

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x35 - 12];
    char isNil;
};

class TreeBase {
public:
    TreeBase() {
        head = (TreeNode*)std::_Tree<std::map<std::wstring, Gff4::FlatRef> >::_Buyheadnode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~TreeBase();
    int unk0;
    TreeNode* head;
    unsigned size;
};

template<class T>
class WStringMap : public TreeBase {
public:
    WStringMap(T defaultValue);
    void ClearAndDeleteValues();
    ~WStringMap();
    std::wstring name;
    T defaultValue;
};

// FUNCTION: 0x0059D3B0
template<class T>
WStringMap<T>::WStringMap(T v) {
    defaultValue.a = 0;
    defaultValue = v;
}

template WStringMap<Gff4::FlatRef>::WStringMap(Gff4::FlatRef);
