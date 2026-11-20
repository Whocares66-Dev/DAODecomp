struct Entry { unsigned next, key, unk8, unkC; };
struct Table { unsigned unk0, mask; Entry entries[1]; };
typedef struct { Table* table; unsigned FUN_009188F0(unsigned* key, unsigned index); } HashTable;
// Searches the indexed chain for a matching key.
// FUNCTION: 0x009188F0
unsigned HashTable::FUN_009188F0(unsigned* key, unsigned index) {
    unsigned current = index;
    Table* t = table;
    Entry* e = &t->entries[current];
    if (e->next != (unsigned)-2 && ((e->key >> 8 ^ e->key) & t->mask) == index) {
        do {
            if (((e->key >> 8 ^ e->key) & t->mask) == index && e->key == *key) return current;
            current = e->next;
            if (current == (unsigned)-1) break;
            e = &t->entries[current];
        } while (true);
    }
    return (unsigned)-1;
}
