
struct Entry
{
    unsigned next;
    unsigned *key;
    unsigned pad[2];
};
struct Table
{
    Entry *entries;
    unsigned mask;
};

// Searches a hash chain for the supplied key.
// FUNCTION: 0x00935C50
unsigned __fastcall FUN_00935C50(Table **self, void *, unsigned **key, unsigned index)
{
    unsigned result = index;
    Table *t = *(Table *volatile *)self;
    Entry *e = (Entry *)((char *)t + result * 16 + 8);

    if (e->next == -2 || (e->key[4] & t->mask) != index)
        return -1;
    while ((e->key[4] & t->mask) != index || e->key != *key)
    {
        result = e->next;
        if (result == -1)
            return -1;
        e = (Entry *)((char *)t + result * 16 + 8);
    }
    return result;
}
