struct FreeListBlock {
    void* block;
    int unk04;
    FreeListBlock* next;
    int unk0C;
    unsigned flags;
    unsigned size;
};

class FreeListOwner {
public:
    int unk00;
    FreeListBlock* head;
    void FUN_0097FE50(void* block, unsigned size);

    void FUN_0097FF40(FreeListBlock* entry);
};

// FUNCTION: 0x0097FF40
void FreeListOwner::FUN_0097FF40(FreeListBlock* entry) {
    if (entry->block != 0) {
        if ((entry->flags & 0x40000000) == 0) {
            FUN_0097FE50(entry->block, entry->size);
        }
        entry->block = 0;
    }
    entry->next = head;
    head = entry;
}
