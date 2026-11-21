struct Node {
    virtual void f0();
    virtual int f1();
    virtual void f2(void*);
    Node* next;
};
struct List {
    int unk0, unk4, count, freeCount, grow;
    Node *head, *tail, *freeHead;

};
Node* __fastcall FUN_00442B40(char*, void*, unsigned);
__forceinline Node* take(List* self, void* unused) {
    if (!self->freeCount) {
        if (self->grow <= 0) return 0;
        self->freeHead = FUN_00442B40((char*)self, unused, self->grow);
        self->freeCount += self->grow;
    }
    Node* node = self->freeHead;
    self->freeHead = node->next;
    return node;
}
// Inserts an item into a linked list, growing its free list as needed.
// FUNCTION: 0x00442CE0
int __fastcall FUN_00442CE0(List* self, void* unused, int index, void* value) {
    Node* node = take(self, unused);
    if (!node) return 0;
    Node* prev;
    if (index < 0 || index >= self->count) prev = self->tail;
    else if (index == 0) prev = 0;
    else {
        prev = self->head;
        int i = 0;
        while (prev && i < index) { prev = prev->next; ++i; }
    }
    if (self->head && prev) { node->next = prev->next; prev->next = node; }
    else { node->next = self->head; self->head = node; }
    if (!self->tail || prev == self->tail) self->tail = node;
    node->f2(value);
    ++self->count;
    --self->freeCount;
    return node->f1();
}



