struct Entry
{
    unsigned flags;
    unsigned hash;
    short value;
    char pad[22];
};
struct Table
{
    unsigned count, mask;
    int pad;
    Entry entries[1];
};
struct FUN_0097DF10;
struct Iterator
{
    FUN_0097DF10 *owner;
    unsigned index;
    void FUN_0097BFC0();
};
struct FUN_0097DF10
{
    Table *table;
    Iterator *Function(Iterator *);
};
__forceinline bool Valid(Iterator &it)
{
    return it.owner && it.owner->table;
}
struct HashSet
{
    Table *table;
    void FUN_0097F2A0();
    void FUN_0097F3F0(unsigned);
    void FUN_0097F170(Entry *, unsigned);
    void FUN_0097F8D0(FUN_0097DF10 *);
};
// Clears the table and inserts every entry from the source table.
// FUNCTION: 0x0097F8D0
void HashSet::FUN_0097F8D0(FUN_0097DF10 *source)
{
    FUN_0097F2A0();
    unsigned count;
    if (source->table && (count = source->table->count) != 0)
    {
        unsigned n = (count * 5) >> 2;
        if (!table || n >= table->count)
            FUN_0097F3F0(n);
        Iterator it;
        source->Function(&it);
        while (Valid(it))
        {
            Table *current = (Table *volatile &)it.owner->table;
            if (it.index > current->mask)
                return;
            Entry *entry = &current->entries[it.index];
            unsigned hash = entry->hash;
            if (entry->flags & 0x20000)
                hash ^= entry->value;
            FUN_0097F170(entry, hash);
            it.FUN_0097BFC0();
        }
    }
}
