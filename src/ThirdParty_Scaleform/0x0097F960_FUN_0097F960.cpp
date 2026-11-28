struct Tail
{
    int a, b, c;
    void FUN_00924FF0(const Tail &);
};
struct Key
{
    unsigned flags;
    unsigned hash;
    short value;
    short pad;
    int last;
};
struct Input
{
    Key *key;
    Tail *tail;
};
struct Entry
{
    Key key;
    Tail tail;
    int pad;
};
struct Table
{
    int unk0;
    unsigned mask;
    int unk8;
    Entry entries[1];
};
struct FUN_0097F960_Type
{
    Table *table;
    int FUN_0097D960(Input *, unsigned);
    void FUN_0097F5A0(Input *, unsigned);
    void FUN_0097F960(Input *);
};
// Copies an input into an existing table entry, or inserts it when no entry is
// found.
// FUNCTION: 0x0097F960
void FUN_0097F960_Type::FUN_0097F960(Input *input)
{
    Key *key = input->key;
    unsigned hash = key->hash;
    if (key->flags & 0x20000)
        hash ^= key->value;
    Table *t = table;
    if (t)
    {
        int i = FUN_0097D960(input, t->mask & hash);
        if (i >= 0)
        {
            Entry *e = &t->entries[i];
            e->key = *key;
            e->tail.FUN_00924FF0(*input->tail);
            return;
        }
    }
    FUN_0097F5A0(input, hash);
}
