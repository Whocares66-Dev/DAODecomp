// Stand-ins for the unnamed Fesl hash table, node, and iterator.
struct Entry { unsigned key; int unk4; Entry* next; };
struct Pair {
    Entry* entry; Entry** slot;
    __forceinline Pair(Entry* e, Entry** s) : entry(e), slot(s) {}
    __forceinline Pair(const Pair& p) : entry(p.entry), slot(p.slot) {}
};
struct Table { int unk0; Entry** buckets; unsigned bucketCount; Pair FUN_0042A1B0(const unsigned& key); };
// Looks up a key in a bucket chain and returns the entry and bucket slot.
// FUNCTION: 0x0042A1B0
Pair Table::FUN_0042A1B0(const unsigned& key) {
    unsigned k = key;
    unsigned count = bucketCount;
    Entry** array = buckets;
    Entry** slot = &array[k % count];
    Entry* entry = *slot;
    while (entry) {
        if (k == entry->key) break;
        entry = entry->next;
    }
    return entry ? Pair(entry, slot) : Pair(array[count], &array[count]);
}
