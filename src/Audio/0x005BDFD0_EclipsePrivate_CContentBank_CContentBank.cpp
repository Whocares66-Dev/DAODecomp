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

struct _Tree {
    int unk0;
    TreeNode* head;
    int unk8;
    int unkC;
    unsigned int size;
    _Tree() {
        head = _Buynode();
        head->isNil = true;
        head->parent = head;
        head->left = head;
        head->right = head;
        unk8 = 0;
        size = 0;
    }
    ~_Tree();
    TreeNode* _Buynode();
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
    std::_Tree tree1;
    std::_Tree tree2;
};
}

// FUNCTION: 0x005BDFD0
EclipsePrivate::CContentBank::CContentBank()
{
    unk20 = 1;
}
