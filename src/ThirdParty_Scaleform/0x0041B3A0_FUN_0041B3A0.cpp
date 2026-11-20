struct Node { int value; Node* next; };
struct Allocator { virtual void unused(); virtual void* Allocate(unsigned size); };
Allocator* FUN_00419210();
struct FUN_0041B1B0 {
    int unk0, unk4;
    Node* head;
    char* unkC;
    void Insert(Node* node);
    Node* FUN_0041B3A0();
};
// Allocates a block of nodes when the free list is empty, then removes its head.
// FUNCTION: 0x0041B3A0
Node* FUN_0041B1B0::FUN_0041B3A0() {
    if (!head) {
        char* block = (char*)FUN_00419210()->Allocate(0x2004);
        if (!block) return 0;
        *(char**)(block + 0x2000) = unkC;
        unkC = block;
        for (unsigned i = 0; i < 0x2000; i += 0x20)
            Insert((Node*)(unkC + i));
    }
    Node* node = head;
    head = node->next;
    return node;
}
