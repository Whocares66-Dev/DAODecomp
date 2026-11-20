struct Key { bool FUN_004424F0(const Key*); };
struct Node { Node* left; Node* right; int unk8; int unkC; Key key; };
struct FeslTree {
    int unk0;
    Node sentinel;
    Node** FUN_00442250(Node** out, Key* key);
};
// Finds the matching node in the tree or returns its sentinel.
// FUNCTION: 0x00442250
Node** FeslTree::FUN_00442250(Node** out, Key* key) {
    Key* k = (Key* volatile&)key;
    Node* end = &sentinel;
    Node* node = (Node*)sentinel.unk8;
    Node* found = &sentinel;
    while (node) {
        if (!node->key.FUN_004424F0(k)) {
            found = node;
            node = node->right;
        } else {
            node = node->left;
        }
    }
    if (found != end && !k->FUN_004424F0(&found->key))
        *out = found;
    else
        *out = end;
    return out;
}


