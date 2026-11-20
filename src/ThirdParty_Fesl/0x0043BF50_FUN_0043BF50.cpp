struct Node { Node* left; Node* right; Node* parent; int unkC; unsigned key; unsigned value; };
struct Pair { unsigned key; unsigned value; };
struct Iterator { Node* node; Iterator(Node* p) : node(p) {} Iterator(const Iterator& x) : node(x.node) {} };
__forceinline Node** output(Node** p, unsigned* v) { *v = 0; return p; }
struct Tree {
    Node* unk0;
    Node sentinel;
    void FUN_0043ABA0(Node** out, Iterator position, Pair* value, unsigned flag);
    unsigned* FUN_0043BF50(unsigned* key);
};
// Finds or inserts the value associated with a key.
// FUNCTION: 0x0043BF50
unsigned* Tree::FUN_0043BF50(unsigned* key) {
    Node* current = sentinel.parent;
    Node* found = &sentinel;
    while (current) {
        if (current->key >= *key) { found = current; current = current->right; }
        else current = current->left;
    }
    if (found == &sentinel || *key < found->key) {
    Pair value;
    value.key = *key;
    
    *(unsigned char*)&key = 0;
    FUN_0043ABA0(output((Node**)&key, &value.value), Iterator(found), &value, (unsigned)key);
    found = (Node*)key;
    }
    return &found->value;
}




