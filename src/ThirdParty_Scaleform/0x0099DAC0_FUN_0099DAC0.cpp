#include <intrin.h>
struct Key
{
    int unk0, unk4, unk8, unkC;
    unsigned hash;
};
struct GASValue
{
    int unk0[3];
    void FUN_00980E50(const GASValue &);
    void FUN_00983480(const GASValue &);
};
struct Value
{
    GASValue first;
    GASValue second;
};
struct Bucket
{
    Value value;
    int unk18[3];
};
struct Buckets
{
    int unk0;
    unsigned mask;
    int unk8[2];
    Bucket entries[1];
};
struct Table;
struct FindResult
{
    Table *table;
    unsigned index;
};
struct Pair
{
    Key **key;
    const Value *value;
    __forceinline Pair(Key **k, const Value &v) : key(k), value(&v)
    {
    }
};
struct Table
{
    Buckets *buckets;
    FindResult FUN_0099CFC0(Key **key, bool fast);
    void FUN_0099CA40(const Pair &, unsigned);
    void FUN_0099DAC0(Key **key, const Value &value, bool fast);
};
__forceinline bool present(Table *t)
{
    if (!t || !t->buckets)
        return false;
    _ReadWriteBarrier();
    return true;
}
// Updates an existing entry or inserts a key and value.
// FUNCTION: 0x0099DAC0
void Table::FUN_0099DAC0(Key **key, const Value &value, bool fast)
{
    {
        FindResult r = FUN_0099CFC0(key, fast);
        Table *table = r.table;
        if (present(table) && r.index <= table->buckets->mask)
        {
            Value &dst = table->buckets->entries[r.index].value;
            dst.first.FUN_00980E50(value.first);
            dst.second.FUN_00983480(value.second);
            return;
        }
    }
    unsigned hash = (*key)->hash;
    FUN_0099CA40(Pair(key, value), hash);
}
