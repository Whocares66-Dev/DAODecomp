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

template<class T> class WStringMap {
public:
    WStringMap(T defaultValue);
    std::_Tree<std::wstring> map;
    std::wstring name;
    T defaultValue;
};

// FUNCTION: 0x005B8710
template<class T> WStringMap<T>::WStringMap(T param_1)
{
    defaultValue = param_1;
}


template WStringMap<void*>::WStringMap(void*);

