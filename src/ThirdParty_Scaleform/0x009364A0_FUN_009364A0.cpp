namespace Math { struct VectorUA4f { int next, key, a, b; VectorUA4f(const void*); }; }
struct Table { int count; unsigned mask; Math::VectorUA4f entries[1]; };
struct HashTable { Table* table; void FUN_009364A0(const unsigned* key); };
// Removes a key from the chained hash table.
// FUNCTION: 0x009364A0
void HashTable::FUN_009364A0(const unsigned* key) {
    Table* t = table;
    if (!t) return;
    unsigned mask = t->mask;
    unsigned hash = *key;
    unsigned current = hash & mask;

    Math::VectorUA4f* entry = &t->entries[current];
    if (entry->next == -2 || (entry->key & mask) != current) return;
    unsigned index = current;
    int previous = -1;

    while ((entry->key & mask) != index || entry->key != hash) {
        previous = current;
        current = entry->next;
        if (current == -1) return;
        entry = &t->entries[current];
    }
    if (index == current) {
        if (entry->next != -1) {
            Math::VectorUA4f* src = &t->entries[entry->next];
            entry->next = -2;
            entry->VectorUA4f::VectorUA4f(src);
            entry = src;
        }
    } else {
        t->entries[previous].next = entry->next;
    }
    entry->next = -2;
    --table->count;
}



