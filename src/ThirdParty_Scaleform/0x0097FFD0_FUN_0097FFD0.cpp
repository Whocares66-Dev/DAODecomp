struct EntryObject { char pad[16]; unsigned hash; };
struct Entry { unsigned next; EntryObject* object; };
struct Table { int count; unsigned mask; Entry entries[1]; };
struct FUN_0097FFD0_context {
    Table* table;
    void FUN_0097FFD0(EntryObject** object);
};
// Removes an object from a chained hash table.
// FUNCTION: 0x0097FFD0
void FUN_0097FFD0_context::FUN_0097FFD0(EntryObject** object) {
    Table* t = table;
    if (!t) return;
    EntryObject* key = *object;
    unsigned mask = t->mask;
    unsigned bucket = key->hash & mask;
    unsigned index = bucket;
    Entry* entry = &t->entries[index];
    if (entry->next == (unsigned)-2 || (entry->object->hash & mask) != bucket) return;
    volatile unsigned savedBucket = bucket;
    unsigned previous = -1;
    while ((entry->object->hash & mask) != (unsigned&)savedBucket || entry->object != key) {
        previous = index;
        index = entry->next;
        if (index == (unsigned)-1) return;
        entry = &t->entries[index];
    }
    if ((unsigned&)savedBucket == index) {
        index = entry->next;
        if (index != (unsigned)-1) {
            Entry* replacement = &t->entries[index];
            entry->next = -2;
            *entry = *replacement;
            entry = replacement;
        }
    } else {
        index = entry->next;
        t->entries[previous].next = index;
    }
    entry->next = -2;
    --table->count;
}





