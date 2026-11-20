// Candidate for 0x004210E0 FUN_004210E0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

// Returns the previous node in an ordered tree traversal.
// FUNCTION: 0x004210E0
TreeNode* FUN_004210E0(TreeNode* node)
{
    TreeNode* p = node->left;
    TreeNode* q;
    if (p != 0) {
        while (p->parent) p = p->parent;
        return p;
    } else {
        p = node->right;
        if (node == p->left) {
            do {
                node = p;
                p = node->right;
            } while (node == p->left);
        }
        if (node->left == p)
            p = node;
    }
    return p;
}

