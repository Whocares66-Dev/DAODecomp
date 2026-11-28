struct Handle
{
    int unk0;
    void *unk4;
    int unk8;
    bool FUN_009A9C50(const Handle &);
};
struct Entry
{
    int unk0;
    union {
        Handle unk4;
        struct
        {
            int pad4;
            int pad8;
            unsigned unkC;
        };
    };
    int unk10;
};
struct Data
{
    int unk0;
    volatile unsigned unk4;
    Entry entries[1];
};
static struct
{
    Data *data;
    // Searches a chained bucket for a matching handle.
    // FUNCTION: 0x009AA900
    unsigned FUN_009AA900(const Handle &key, unsigned index)
    {
        Data *d = data;
        Entry *e = &d->entries[index];
        unsigned current = index;
        if (e->unk0 != -2 && (d->unk4 & e->unkC) == index)
        {
            do
            {
                if ((d->unk4 & e->unkC) == index && e->unk4.FUN_009A9C50(key))
                    return current;
                current = e->unk0;
                if (current == -1)
                    break;
                d = data;
                e = &d->entries[current];
            } while (true);
        }
        return -1;
    }

} table;
unsigned invoke(const Handle &key, unsigned index)
{
    return table.FUN_009AA900(key, index);
}
