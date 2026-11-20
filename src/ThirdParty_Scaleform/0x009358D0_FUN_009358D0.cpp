struct Entry { unsigned next, hash, unk8, unkC; };
struct Table { unsigned unk0, mask; Entry entries[1]; };
struct FUN_009358D0_object {
    Table* table;
    unsigned FUN_009358D0(unsigned** key, unsigned index);
};
// Finds an entry with a matching hash along its collision chain.
// FUNCTION: 0x009358D0
unsigned FUN_009358D0_object::FUN_009358D0(unsigned** key, unsigned index) {
    unsigned result = index;
    Table* t = table;
    Entry* e = &t->entries[index];
    if (e->next != 0xfffffffe && (e->hash & t->mask) == index) {
        for (;;) {
            const unsigned& hash = e->hash;
            const unsigned& mask = t->mask;
            if ((hash & mask) == index && hash == **key) break;
            result = e->next;
            if (result == 0xffffffff) return 0xffffffff;
            e = &t->entries[result];
        }
        return result;
    }
    return 0xffffffff;
}
