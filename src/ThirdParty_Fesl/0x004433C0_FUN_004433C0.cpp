struct Node { Node* left; Node* right; };
struct Owner {
    int unk0;
    Node* left;
    Node* right;
    Node* root;
    char unk10;
    int count;
    void FUN_00442330(Node*);
    Node* FUN_00442EE0(Node*, Node**);
    Owner& FUN_004433C0(const Owner&);
};
// Copies the tree and its element count from another owner.
// FUNCTION: 0x004433C0
Owner& Owner::FUN_004433C0(const Owner& other) {
    if (this != &other) {
        FUN_00442330(root);
        left = (Node*)&left;
        right = (Node*)&left;
        root = 0;
        unk10 = 0;
        count = 0;
        if (other.root) {
            Node* n;
            n = FUN_00442EE0(other.root, &left);
            root = n;
            Node* p = root;
            while (p->left) p = p->left;
            left = p;
            p = root;
            while (p->right) p = p->right;
            right = p;
            count = other.count;
        }
    }
    return *this;
}


