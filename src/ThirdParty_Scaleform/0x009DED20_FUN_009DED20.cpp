struct Value
{
    unsigned unk0;
    unsigned short unk4;
    unsigned char unk6, unk7, unk8, unk9, unkA;
    signed char unkB;
    unsigned unkC;
};
__forceinline unsigned Hash(const Value &v)
{
    return (v.unkB & 0xff) ^ (v.unk9 * 2) ^ v.unkA ^ v.unk8 ^ v.unk7 ^ v.unk6 ^ v.unk4 ^ (v.unk0 >> 6) ^ v.unk0;
}
struct Entry
{
    unsigned next;
    Value value;
    __forceinline Entry(const Entry &o) : next(o.next), value(o.value)
    {
    }
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct Holder
{
    Table *table;
    void FUN_009DD3C0(unsigned);
    void FUN_009DED20(const Value &, unsigned);
};
// Inserts an entry into a chained hash table.
// FUNCTION: 0x009DED20
void Holder::FUN_009DED20(const Value &value, unsigned hash)
{
    if (!table)
        FUN_009DD3C0(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_009DD3C0(table->mask * 2 + 2);
    hash &= table->mask;
    ++table->count;
    Table *t = table;
    Entry *entry = &t->entries[hash];
    if (entry->next == 0xfffffffe)
    {
        entry->next = 0xffffffff;
        entry->value = value;
        return;
    }
    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != 0xfffffffe);
    Entry *freeEntry = &t->entries[freeIndex];
    Value &v = entry->value;
    unsigned home = Hash(v) & t->mask;
    if (home == hash)
    {
        if (freeEntry)
            freeEntry->Entry::Entry(*entry);
        entry->value = value;
        entry->next = freeIndex;
    }
    else
    {
        Entry *prev = &t->entries[Hash(entry->value) & t->mask];
        while (prev->next != hash)
            prev = &t->entries[prev->next];
        if (freeEntry)
            freeEntry->Entry::Entry(*entry);
        prev->next = freeIndex;
        entry->value = value;
        entry->next = 0xffffffff;
    }
}
