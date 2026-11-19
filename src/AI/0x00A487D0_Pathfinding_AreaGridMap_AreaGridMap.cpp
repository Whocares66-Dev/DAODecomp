namespace Pathfinding {
    struct AreaGridIter;
}
namespace std {
    struct _Tree {
        Pathfinding::AreaGridIter erase(Pathfinding::AreaGridIter first, Pathfinding::AreaGridIter last);
    };
}
namespace ECMemory {
    void operator_delete(void* p);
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
    struct AreaGridIter {
        void* cont;
        void* node;
        AreaGridIter(void* c, void* n) : cont(c), node(n) {}
    };
    struct MapBase {
        int pad0;
        TreeNode* head;
        int unk8;
        int unkC;
        int unk10;
        ~MapBase() {
            ((std::_Tree*)this)->erase(AreaGridIter(this, head->left), AreaGridIter(this, head));
            ECMemory::operator_delete(head);
            head = 0;
            unk8 = 0;
        }
    };
    class AreaGridMap : public MapBase {
    public:
        ~AreaGridMap();
        void Clear();
    };
}

// FUNCTION: 0x00A487D0
Pathfinding::AreaGridMap::~AreaGridMap()
{
    Clear();
}
