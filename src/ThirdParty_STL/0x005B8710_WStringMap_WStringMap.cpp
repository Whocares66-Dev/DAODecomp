// Candidate for 0x004F6EB0 NamedWStringMap::NamedWStringMap.

namespace std {
struct wstring {
    wstring();
    ~wstring();
    char pad[0x1c];
};

struct _TreeNode {
    _TreeNode* left;
    _TreeNode* parent;
    _TreeNode* right;
    char pad[0x2d - 12];
    char isNil;
};

template<class K>
struct _Tree {
    int unk0;
    _TreeNode* head;
    unsigned int size;
    static void* _Buyheadnode();
    _Tree() {
        head = (_TreeNode*)_Buyheadnode();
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
    std::_Tree<std::wstring> map;
    std::wstring name;
    void* defaultValue;
};

// FUNCTION: 0x005B8710
NamedWStringMap::NamedWStringMap(void* param_1)
{
    defaultValue = param_1;
}
