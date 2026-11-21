struct Node { Node* left; Node* right; Node* parent; };
// Rotates a node with its left child and returns the updated root.
// FUNCTION: 0x00421160
Node* FUN_00421160(Node* node, Node* root) {
    Node* child = node->left;
    node->left = child->right;
    if (child->right) child->right->parent = node;
    child->parent = node->parent;
    if (node == root) root = child;
    else if (node == node->parent->right) node->parent->right = child;
    else node->parent->left = child;
    child->right = node;
    node->parent = child;
    return root;
}
