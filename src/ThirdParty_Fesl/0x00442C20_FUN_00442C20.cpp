struct Node {
    virtual void f0();
    virtual int f1();
    virtual void f2(int);
    Node* next;
};

Node* __fastcall FUN_00442A80(char*, void*, unsigned);
struct List {
    char pad[8];
    int count;
    int available;
    int growth;
    Node* head;
    Node* tail;
    Node* freeList;

    __forceinline Node* allocate() {
    if (available == 0) {
        if (growth <= 0) return 0;
        freeList = ((Node* (__thiscall *)(char*, unsigned))FUN_00442A80)((char*)this, growth);
        available += growth;
    }
    Node* node = freeList;
    freeList = node->next;
    return node;
    }
    int FUN_00442C20(int, int);
};
// Inserts a value into the linked list using a node from its free list.
// FUNCTION: 0x00442C20
int List::FUN_00442C20(int index, int value) {
    Node* node = allocate();
    if (!node) return 0;
    Node* pos;
    if (index < 0 || index >= count) pos = tail;
    else if (index == 0) pos = 0;
    else {
        pos = head;
        int i = 0;
        while (pos && i < index) { pos = pos->next; ++i; }
    }
    if (head && pos) { node->next = pos->next; pos->next = node; }
    else { node->next = head; head = node; }
    if (!tail || pos == tail) tail = node;
    node->f2(value);
    ++count;
    --available;
    return node->f1();
}




