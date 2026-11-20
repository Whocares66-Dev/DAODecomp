struct Entry { unsigned next, hash, key; };
struct Table { int count; unsigned mask; Entry entries[1]; };
struct HashTable {
    Table* table;
    void FUN_00972C50(const unsigned* key);
};
// Removes a key from the chained hash table.
// FUNCTION: 0x00972C50
void HashTable::FUN_00972C50(const unsigned* key) {
    Table* t = table;
    if (!t) return;
    unsigned k = *key;
    unsigned index = (k >> 6 ^ k) & t->mask;
    Entry* e = &t->entries[index];
    if (e->next == -2 || e->hash != index) return;
    unsigned hash = index;
    unsigned prev = -1;
    while (e->hash != hash || e->key != k) {
        prev = index;
        index = e->next;
        if (index == -1) return;
        e = &t->entries[index];
    }
    if (hash == index) {
        unsigned next = e->next;
        if (next != -1) {
            e->next = -2;
            Entry* n = &t->entries[next];
            *e = *n;
            e = n;
        }
    } else {
        t->entries[prev].next = e->next;
    }
    e->next = -2;
    --table->count;
}

