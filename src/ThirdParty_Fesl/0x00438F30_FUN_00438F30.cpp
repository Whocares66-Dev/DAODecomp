struct Buffer {
    void FUN_0041CEC0(void* p, int size);
};

struct FeslNode {
    FeslNode* next;
    int unk04;
    void* cursor;
    int unk0C;
    void* end;
    Buffer allocator;
};

struct FeslList {
    FeslNode* next;
    int unk04;
    Buffer allocator;
    void Clear();
};


// FUNCTION: 0x00438F30
void FeslList::Clear() {
    FeslNode* following = next;
    while (following != (FeslNode*)this) {
        FeslNode* node = following;
        following = node->next;
        void* cursor = node->cursor;
        int count = (char*)node->end - (char*)cursor;
        if (count > 1 && cursor != 0)
            node->allocator.FUN_0041CEC0(cursor, count);
        allocator.FUN_0041CEC0(node, 0x18);
    }
}
