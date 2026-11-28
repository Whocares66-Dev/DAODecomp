struct Key
{
    int unk0, unk4, unk8, unkC;
    unsigned hash;
};
struct Buckets
{
    int unk0;
    unsigned mask;
};
struct Table;
struct FindResult
{
    Table *table;
    int index;
};
struct Table
{
    Buckets *buckets;
    int FUN_0099B9D0(Key **key, unsigned hash);
    FindResult Find(Key **key);
    FindResult FUN_0099CFC0(Key **key, bool fast);
    __forceinline FindResult Fast(Key **key)
    {
        FindResult r;
        if (buckets)
        {
            int i = FUN_0099B9D0(key, (*key)->hash & buckets->mask);
            if (i >= 0)
            {
                r.table = this;
                r.index = i;
                return r;
            }
        }
        r.table = 0;
        r.index = 0;
        return r;
    }
};
// Looks up a key, optionally using its existing hash directly.
// FUNCTION: 0x0099CFC0
FindResult Table::FUN_0099CFC0(Key **key, bool fast)
{
    FindResult r;
    FindResult *p;
    if (fast)
    {
        if (buckets)
        {
            int i = FUN_0099B9D0(key, (*key)->hash & buckets->mask);
            if (i >= 0)
            {
                r.index = i;
                r.table = this;
                p = &r;
                goto done;
            }
        }
        r.table = 0;
        r.index = 0;
        p = &r;
    }
    else
    {
        p = &Find(key);
    }
done:
    return *p;
}
