// Moves every node whose masked key equals the argument to the front of the list.
// List head is a sentinel node embedded at +0x2c; node->next is at +4, node->prev at +0, key at +0x20.

struct FUN_009DFC50_Node {
    FUN_009DFC50_Node* prev;
    FUN_009DFC50_Node* next;
    char pad0[0x18];
    unsigned short key;
};

struct FUN_009DFC50_Type {
    char pad0[0x2c];
    FUN_009DFC50_Node head;
    void FUN_009DF780(FUN_009DFC50_Node* node);
    void FUN_009DFC50(unsigned int key);
};

// FUNCTION: 0x009DFC50
void FUN_009DFC50_Type::FUN_009DFC50(unsigned int key) {
    FUN_009DFC50_Node* sentinel = &head;
    FUN_009DFC50_Node* node = sentinel->next;
    while (node != sentinel) {
        FUN_009DFC50_Node* next = node->next;
        if ((node->key & 0xffff3fff) == key) {
            FUN_009DF780(node);
            node->prev->next = node->next;
            node->next->prev = node->prev;
            node->next = sentinel->next;
            node->prev = sentinel;
            sentinel->next->prev = node;
            sentinel->next = node;
        }
        node = next;
    }
}
