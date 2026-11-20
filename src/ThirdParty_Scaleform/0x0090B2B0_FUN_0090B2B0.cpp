// Hash table lookup: finds the index of the entry whose key equals *key, starting at its home bucket.
struct HashEntry { unsigned next; unsigned key; };
struct HashTable { unsigned count; unsigned mask; HashEntry entries[1]; };
struct HashSet { HashTable* table; unsigned FindIndex(const unsigned* key, unsigned hash) const; };

// FUNCTION: 0x0090B2B0
unsigned HashSet::FindIndex(const unsigned* key, unsigned hash) const
{
    const HashTable* t = table;
    const HashEntry* e = &t->entries[hash];
    unsigned idx = hash;
    if (e->next != 0xFFFFFFFE && ((e->key >> 6 ^ e->key) & t->mask) == hash) {
        for (;;) {
            unsigned k = e->key;
            if (((k >> 6 ^ k) & t->mask) == hash && k == *key)
                return idx;
            idx = e->next;
            if (idx == 0xFFFFFFFF)
                break;
            e = &t->entries[idx];
        }
    }
    return 0xFFFFFFFF;
}
