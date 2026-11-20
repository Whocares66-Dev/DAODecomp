struct TreeNode {
    TreeNode* left;
    TreeNode* right;
    TreeNode* parent;
    unsigned char color;
};

// Returns the next node in an ordered tree traversal.
// FUNCTION: 0x00421120
TreeNode* FUN_00421120(TreeNode* node)
{
    TreeNode* parent = node->parent;
    if (parent->parent == node && node->color == 0)
        return node->left;

    TreeNode* r = node->right;
    if (r != 0) {
        while (r->left != 0)
            r = r->left;
        return r;
    }
    TreeNode* p;
    p = node->parent;
    if (node == p->right) {
        do {
            node = p;
            p = p->parent;
        } while (node == p->right);
    }
    return p;
}
