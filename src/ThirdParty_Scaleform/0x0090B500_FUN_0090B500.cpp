struct Entry { int next; unsigned hash; unsigned a, b; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct HashTable {
    Table* table;
    void FUN_0090BA30(unsigned);
    void FUN_0090B500(const unsigned* value, unsigned hash);
};
// Inserts a pair into the hash table, relocating a displaced entry when necessary.
// FUNCTION: 0x0090B500
void HashTable::FUN_0090B500(const unsigned* value, unsigned hash) {
    if (!table) FUN_0090BA30(8);
    else if (table->count * 5 > table->mask * 4 + 4) FUN_0090BA30(table->mask * 2 + 2);
    Table* current = table; ++*(volatile unsigned*)&current->count;
    unsigned index = *(volatile unsigned*)&hash; index &= current->mask;
    Table* t = table;
    Entry* e = &t->entries[index];
    int next = e->next;
    if (next == -2) {
        e->next = -1;
        e->a = value[0]; e->b = value[1]; e->hash = index;
        return;
    }
    unsigned freeIndex = index;
    do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != -2);
    Entry* freeEntry = &t->entries[freeIndex];
    if (e->hash == index) {
        if (freeEntry) { freeEntry->next = next; freeEntry->hash = e->hash; freeEntry->a = e->a; freeEntry->b = e->b; }
        e->a = value[0]; e->b = value[1]; e->next = freeIndex; e->hash = index;
    } else {
        Entry* previous = &t->entries[e->hash];
        while (previous->next != index) previous = &t->entries[previous->next];
        if (freeEntry) { freeEntry->next = next; freeEntry->hash = e->hash; freeEntry->a = e->a; freeEntry->b = e->b; }
        previous->next = freeIndex;
        e->a = value[0]; e->b = value[1]; e->next = -1; e->hash = index;
    }
}


