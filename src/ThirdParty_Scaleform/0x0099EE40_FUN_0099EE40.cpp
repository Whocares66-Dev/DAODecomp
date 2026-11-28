struct Entry
{
    unsigned next, hash, value;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct HashTable
{
    Table *table;
    void FUN_0099EB90(unsigned);
    void FUN_0099EE40(unsigned *value, unsigned hash);
};
// Inserts a value into the hash table, relocating a displaced entry when
// needed.
// FUNCTION: 0x0099EE40
void HashTable::FUN_0099EE40(unsigned *value, unsigned hash)
{
    if (!table)
        FUN_0099EB90(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_0099EB90(table->mask * 2 + 2);
    hash &= table->mask;
    ++table->count;
    Table *t = table;
    Entry *e = &t->entries[hash];
    unsigned next = e->next;
    if (next == (unsigned)-2)
    {
        e->next = -1;
        e->value = *value;
        e->hash = hash;
        return;
    }
    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != (unsigned)-2);
    Entry *freeEntry = &t->entries[freeIndex];
    if (e->hash == hash)
    {
        if (freeEntry)
        {
            freeEntry->next = next;
            freeEntry->hash = e->hash;
            freeEntry->value = e->value;
        }
        e->value = *value;
        e->next = freeIndex;
        e->hash = hash;
    }
    else
    {
        Entry *prev = &t->entries[e->hash];
        while (prev->next != hash)
            prev = &t->entries[prev->next];
        if (freeEntry)
        {
            freeEntry->next = next;
            freeEntry->hash = e->hash;
            freeEntry->value = e->value;
        }
        prev->next = freeIndex;
        e->value = *value;
        e->next = -1;
        e->hash = hash;
    }
}
