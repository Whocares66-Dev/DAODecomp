struct ECMemory {
    static void __cdecl Free(void* p);
};

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x15 - 12];
    bool isNil;
};

template<class T> struct _Tree {
    int unk0;
    TreeNode* head;
    int unk8;
    int unkC;
    unsigned int size;
    void _Erase(void* node);
    struct iterator {
        const void* cont;
        TreeNode* ptr;
        iterator(TreeNode* p, const void* c) : cont(c), ptr(p) {}
    };
    iterator erase(iterator first, iterator last);
    __forceinline iterator begin() { return iterator(head->left, this); }
    __forceinline iterator end() { return iterator(head, this); }
    __forceinline ~_Tree() {
        head->parent = head;
        unk8 = 0;
        head->left = head;
        head->right = head;
        erase(begin(), end());
        delete head;
        head = 0;
        unk8 = 0;
    }
};
}

namespace Core {
    template<class T> void __fastcall ClearMapOfOwnedVectors(T* map);
}

namespace std {
template<class K, class V> struct map {
    int unk0;
    std::TreeNode* head;
    int unk8;
    int unkC;
    unsigned int size;
    struct iterator {
        const void* cont;
        std::TreeNode* ptr;
        iterator(std::TreeNode* p, const void* c) : cont(c), ptr(p) {}
    };
    iterator erase(iterator first, iterator last);
    __forceinline ~map() {
        erase(iterator(head->left,this),iterator(head,this));
        delete head;
        head = 0;
        unk8 = 0;
    }
};

}

namespace EclipsePrivate {
class CContentBank {
public:
    virtual ~CContentBank();
    virtual void Load();
    virtual void PrecacheGroup();
    virtual void Precache();
    virtual unsigned int GetMemoryUsedKB();
    virtual void GetGroupProperty();

    CContentBank();
private:
    std::wstring name;
    int unk20;
    std::map<int, void*> tree1;
    std::_Tree<int> tree2;
};
}

// FUNCTION: 0x005BE080
EclipsePrivate::CContentBank::~CContentBank()
{
    unk20--;
    Core::ClearMapOfOwnedVectors(&tree1);
    tree2._Erase(tree2.head->parent);
}
