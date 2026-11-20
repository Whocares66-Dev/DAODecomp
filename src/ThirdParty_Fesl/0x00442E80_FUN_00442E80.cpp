// Candidate for 0x00442E80 FUN_00442E80. Check: python tools/daocheck.py <this file>

// Tree node stand-in: links at +0, +4, +8 (as FUN_004210E0 reads them), and an interface
// member at +0x10 whose vftable is stored when the node is torn down.
struct TreeNodeIface {
    virtual ~TreeNodeIface() {}
};
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    int color;
    TreeNodeIface iface;
};

// Allocator object at tree+0x18: its method frees a node (stdcall, ecx = this, unused).
struct FeslAllocator {
    void __thiscall FUN_0041CEC0(void *p, int unused);
};

// Callees (declarations from the packet; verified against their matched files).
TreeNode* FUN_004210E0(TreeNode* node);
void FUN_00425630(void* node, void* head);

// Tree stand-in: head sentinel at +4, element count at +0x14, allocator at +0x18.
struct FeslTree {
    int pad0;
    TreeNode* head;        // +4 (this+4 is the sentinel the nodes link to)
    int pad8[3];
    int count;             // +0x14
    FeslAllocator alloc;   // +0x18

    void FUN_00442250(int* out, int value);
    int FUN_00442E80(int param);
};

// Removes the node 'param' from the tree when it is not the head sentinel.
// FUNCTION: 0x00442E80
int FeslTree::FUN_00442E80(int param)
{
    FUN_00442250(&param, param);
    TreeNode* node = (TreeNode*)param;
    if (node != (TreeNode*)((char*)this + 4)) {
        count = count - 1;
        FUN_004210E0(node);
        FUN_00425630(node, (char*)this + 4);
        node->iface.TreeNodeIface::~TreeNodeIface();
        alloc.FUN_0041CEC0(node, 0x28);
        return 1;
    }
    return 0;
}
