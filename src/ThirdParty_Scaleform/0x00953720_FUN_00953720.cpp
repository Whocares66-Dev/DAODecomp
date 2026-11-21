struct RefObj { int unk0[3]; int unkC; unsigned unk10; void FUN_009802B0(); };
struct RefHandle { int unk0; RefObj* object; void FUN_00951820(); };
struct CopyRecord : RefHandle { int unk8; CopyRecord& operator=(const CopyRecord&); };
struct Table { int count; unsigned mask; CopyRecord entries[1]; };
struct Hash { Table* table; void FUN_00953720(RefObj**); };
// Removes a referenced object from its hash chain.
// FUNCTION: 0x00953720
void Hash::FUN_00953720(RefObj** key) {
    Table* t = table;
    if (!t) return;
    RefObj* obj = *key;
    unsigned mask = t->mask;
    unsigned hash = obj->unk10 & mask;
    unsigned index = hash;
    CopyRecord* entry = &t->entries[index];
    if (entry->unk0 == -2 || (entry->object->unk10 & mask) != hash) return;
    *(volatile unsigned*)&key = hash;
    unsigned prev = -1;
    while ((entry->object->unk10 & mask) != (unsigned)key || entry->object != obj) {
        prev = index;
        index = entry->unk0;
        if (index == -1) return;
        entry = &t->entries[index];
    }
    if ((unsigned)key == index) {
        unsigned next = entry->unk0;
        if (next != -1) {
            CopyRecord* replacement = &t->entries[next];
            entry->FUN_00951820();
            *entry = *replacement;
            entry = replacement;
        }
    } else t->entries[prev].unk0 = entry->unk0;
    RefObj* victim = entry->object;
    if (--victim->unkC == 0) victim->FUN_009802B0();
    entry->unk0 = -2;
    --table->count;
}
