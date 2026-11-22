struct FeslTreeNode {
    FeslTreeNode* left;
    FeslTreeNode* right;
    FeslTreeNode* parent;
    unsigned char color;
};

static __forceinline void RotateLeft(FeslTreeNode* node, FeslTreeNode*& root) {
    FeslTreeNode* child = node->right;
    node->right = child->left;
    if (child->left) child->left->parent = node;
    child->parent = node->parent;
    if (node == root) root = child;
    else if (node == node->parent->left) node->parent->left = child;
    else node->parent->right = child;
    child->left = node;
    node->parent = child;
}
static __forceinline void RotateRight(FeslTreeNode* node, FeslTreeNode*& root) {
    FeslTreeNode* child = node->left;
    node->left = child->right;
    if (child->right) child->right->parent = node;
    child->parent = node->parent;
    if (node == root) root = child;
    else if (node == node->parent->right) node->parent->right = child;
    else node->parent->left = child;
    child->right = node;
    node->parent = child;
}
// Inserts and balances a red-black tree node.
// FUNCTION: 0x00421200
void FUN_00421200(FeslTreeNode* node, FeslTreeNode* parent, FeslTreeNode* head, int left) {
    node->parent = parent;
    node->left = 0;
    node->right = 0;
    node->color = 0;
    if (!left) {
        parent->right = node;
        if (parent == head) {
            head->parent = node;
            head->left = node;
        } else if (parent == head->right) head->right = node;
    } else {
        parent->left = node;
        if (parent == head->left) head->left = node;
    }
    while (node != head->parent && node->parent->color == 0) {
        FeslTreeNode* p = node->parent;
        FeslTreeNode* grand = p->parent;
        if (p == grand->right) {
            FeslTreeNode* uncle = grand->left;
            if (uncle && uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                grand->color = 0;
                node = grand;
            } else {
                if (node == p->left) {
                    FeslTreeNode* root = head->parent;
                    node = node->parent;
                    RotateRight(node, root);
                    head->parent = root;
                }
                node->parent->color = 1;
                grand->color = 0;
                FeslTreeNode* root = head->parent;
                RotateLeft(grand, root);
                head->parent = root;
            }
        } else {
            FeslTreeNode* uncle = grand->right;
            if (uncle && uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                grand->color = 0;
                node = grand;
            } else {
                if (node == p->right) {
                    FeslTreeNode* root = head->parent;
                    node = node->parent;
                    RotateLeft(node, root);
                    head->parent = root;
                }
                node->parent->color = 1;
                grand->color = 0;
                FeslTreeNode* root = head->parent;
                RotateRight(grand, root);
                head->parent = root;
            }
        }
    }
    head->parent->color = 1;
}
