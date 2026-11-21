#pragma once

namespace std {
struct wstring {
    wstring();
    ~wstring();
    char pad[0x1c];
};
}

namespace std {
struct _TreeNode {
    _TreeNode* left;
    _TreeNode* parent;
    _TreeNode* right;
    char pad[0x2d - 12];
    char isNil;
};
}

namespace std {
template<class K>
struct _Tree {
    int unk0;
    _TreeNode* head;
    unsigned int size;
    static void* _Buynode();
    _Tree() {
        head = (_TreeNode*)_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~_Tree();
};
}

class NamedWStringMap {
public:
    NamedWStringMap(void* defaultValue);
    std::_Tree<std::wstring> map;  // +0x0 own, 2 files [width from tsv]; also: template<class K, class V> class map (used, 1 files), std::_Tree<void*> map (used, 1 files), std::map<std::wstring,void*> map (structs.csv, 1 files)
    std::wstring name;  // +0xC own, 2 files; also: std::wstring defaultName (used, 2 files)
    void* defaultValue;  // +0x28 own, 4 files
};

