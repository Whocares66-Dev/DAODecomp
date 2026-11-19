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
        bool RemoveAreaGrid(int key);
        int Find(int key);
        void FUN_00A486B0(int* key);
        int pad0;
        TreeNode* head;
        int unk8;
        int unkC;
        int unk10;
    };
}

// FUNCTION: 0x00A48730
bool Pathfinding::AreaGridMap::RemoveAreaGrid(int key)
{
    if (Find(key) != 0) {
        FUN_00A486B0(&key);
    }
    return true;
}
