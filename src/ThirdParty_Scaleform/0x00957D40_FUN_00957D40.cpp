struct RefObj { int unk0[3]; int unkC; unsigned unk10; void FUN_009802B0(); };
struct Holder { int unk0[5]; Holder* Assign(const Holder&); };
struct Source { RefObj* ref; Holder holder; };
struct Object { int next; RefObj* ref; Holder holder; Object* FUN_009537F0(const Object*); Object* FUN_00953840(Source*, int); };
struct Table { unsigned count, mask; Object entries[1]; };
struct Hash { Table* table; void FUN_009563F0(unsigned); void FUN_00957D40(Source*, unsigned); };
// Inserts an entry into the hash table, relocating an occupied bucket when needed.
// FUNCTION: 0x00957D40
void Hash::FUN_00957D40(Source* src, unsigned hash) {
    unsigned& index = hash;
    if (!table) FUN_009563F0(8);
    else if (table->count * 5 > (table->mask + 1) * 4) FUN_009563F0((table->mask + 1) * 2);
    index &= table->mask;
    ++table->count;
    Table* t = table;
    Object* entry = &t->entries[index];
    if (entry->next == -2) { entry->FUN_00953840(src, -1); return; }
    unsigned freeIndex = index;
    do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != -2);
    Object* freeEntry = &t->entries[freeIndex];
    unsigned home = entry->ref->unk10 & t->mask;
    if (home == index) {
        if (freeEntry) freeEntry->FUN_009537F0(entry);
        RefObj* ref = src->ref;
        ++ref->unkC;
        RefObj* old = entry->ref;
        if (--old->unkC == 0) old->FUN_009802B0();
        entry->ref = ref;
        entry->holder.Assign(src->holder);
        entry->next = freeIndex;
    } else {
        Object* prev = &t->entries[home];
        while (prev->next != index) prev = &t->entries[prev->next];
        if (freeEntry) freeEntry->FUN_009537F0(entry);
        prev->next = freeIndex;
        RefObj* ref = src->ref;
        ++ref->unkC;
        RefObj* old = entry->ref;
        if (--old->unkC == 0) old->FUN_009802B0();
        entry->ref = ref;
        entry->holder.Assign(src->holder);
        entry->next = -1;
    }
}

