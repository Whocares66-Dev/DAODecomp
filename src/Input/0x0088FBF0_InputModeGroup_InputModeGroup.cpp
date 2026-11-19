// Candidate for 0x0088FBF0 InputModeGroup::InputModeGroup.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad0[0x15 - 12];
    unsigned char isNil;
};

namespace std {
class _Tree {
public:
    _Tree()
    {
        head = _Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        isNil = 0;
    }
    TreeNode* _Buynode();
    ~_Tree();
    int pad0;
    TreeNode* head;
    unsigned size;
    char pad2[4];
    unsigned char isNil;
    char pad1[3];
};
}

class InputModeGroup {
public:
    class TextSet {
    public:
        TextSet(bool flag);
        ~TextSet();
        char pad0[0x2c];
    };
    char flag0;
    char flag1;
    char pad1[2];
    std::_Tree items;
    std::_Tree barred;
    char flag2;
    char pad2[3];
    TextSet ts1;
    TextSet ts2;
    InputModeGroup();
};

// FUNCTION: 0x0088FBF0
InputModeGroup::InputModeGroup()
    : flag0(0), flag1(0), items(), barred(), flag2(0), ts1(false), ts2(false)
{
}
