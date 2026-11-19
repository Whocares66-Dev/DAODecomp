namespace std {
    struct _Tree {
        static void* _Buynode();
    };
}

namespace Pathfinding {
    struct TreeNode {
        TreeNode* left;
        TreeNode* parent;
        TreeNode* right;
        int unk0C;
        int unk10;
        unsigned char unk14;
        unsigned char isNil;
    };

    class AreaGridMap {
    public:
        AreaGridMap();
        int pad0;
        TreeNode* head;
        int unk8;
        int unkC;
        int unk10;
    };
}

// FUNCTION: 0x00A487A0
Pathfinding::AreaGridMap::AreaGridMap()
{
    head = (TreeNode*)std::_Tree::_Buynode();
    head->isNil = 1;
    head->parent = head;
    head->left = head;
    head->right = head;
    unk8 = 0;
    unk10 = 0;
}
