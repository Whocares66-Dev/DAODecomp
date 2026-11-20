struct Node { int active; int pad04[3]; Node* left; Node* right; };
struct Helper { void FUN_009DEB40(Node*); };
struct Owner {
    int pad00[27];
    Node* head;
    int pad70[3];
    Helper helper;
    void FUN_009DF730(Node* node);
};

// FUNCTION: 0x009DF730
void Owner::FUN_009DF730(Node* node) {
    if (node) {
        FUN_009DF730(node->left);
        FUN_009DF730(node->right);
        if (node->active)
            helper.FUN_009DEB40(node);
        node->active = 0;
        node->left = head;
        head = node;
    }
}
