struct DAOHashOwner
{
    char *table;
    int FUN_009D83D0(const unsigned char *);
};
struct Entry
{
    unsigned short a, b;
    int value;
};
struct PageTable
{
    unsigned count, capacity;
    int unk8;
    Entry **pages;
    void FUN_009D7930(unsigned);
};
__forceinline char *lookup(DAOHashOwner *hash, unsigned key)
{
    int i = hash->FUN_009D83D0((unsigned char *)&key);
    if (i < 0)
        return 0;
    return hash->table + 16 + i * 12;
}
// Checks two keys and appends their pair and value to a paged array.
// FUNCTION: 0x009DA170
void __fastcall FUN_009DA170(char *self, void *, unsigned a, unsigned b, int value)
{
    DAOHashOwner *hash = (DAOHashOwner *)(self + 0x5c);
    if (lookup(hash, (unsigned short)a))
    {
        if (lookup(hash, (unsigned short)b))
        {
            PageTable *pages = (PageTable *)(self + 0x74);
            Entry e;
            e.a = a;
            e.b = b;
            e.value = value;
            unsigned index = pages->count >> 6;
            if (index >= pages->capacity)
                pages->FUN_009D7930(index);
            pages->pages[index][pages->count & 63] = e;
            ++pages->count;
        }
    }
}
