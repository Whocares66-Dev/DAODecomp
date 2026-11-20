// Candidate for 0x009DC920 FUN_009DC920. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Recursive search of a tree: a node whose first int matches the key, looking
// first at the child (+0x10) and then at the sibling (+0x14).
struct FindNode {
    int key;          // +0x00
    int unk4[3];     // +0x04
    FindNode* child;  // +0x10
    FindNode* next;   // +0x14
};

// FUNCTION: 0x009DC920
FindNode* FUN_009DC920(FindNode* node, int key)
{
    while (node) {
        if (node->key == key)
            return node;
        FindNode* found = FUN_009DC920(node->child, key);
        if (found)
            return found;
        node = node->next;
    }
    return 0;
}
