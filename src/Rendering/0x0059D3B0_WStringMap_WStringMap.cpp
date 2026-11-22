// Candidate for 0x0059D3B0 WStringMap<Gff4::FlatRef>::WStringMap. Check: python tools/daocheck.py <this file>

#include "Gff4/FlatRef.h"  // verified class header (tools/adopt.py)
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
template<class K, class V> struct map {
    V& operator[](const K&);
};

template<class T> class _Tree {
public:
    static void* _Buyheadnode();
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
    defaultValue.file = 0;
    defaultValue = v;
}

template WStringMap<Gff4::FlatRef>::WStringMap(Gff4::FlatRef);
