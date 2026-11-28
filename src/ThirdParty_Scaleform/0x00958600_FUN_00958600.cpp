struct RefObj
{
    int pad[3];
    int count;
    unsigned hash;
    void FUN_009802B0();
};
struct Holder
{
    int data[5];
    Holder *Assign(const Holder &);
};
struct Input
{
    RefObj **ref;
    Holder *value;
};
struct Source
{
    RefObj *ref;
    Holder value;
    void FUN_00952090(Input *);
};
struct Object
{
    unsigned next;
    RefObj *ref;
    Holder value;
    Object *FUN_009537F0(const Object *);
    Object *FUN_00953840(Source *, int);
};
struct Table
{
    unsigned count, mask;
    Object entries[1];
};
struct Hash
{
    Table *table;
    void FUN_009563F0(unsigned);
    void FUN_00958600(Input *, unsigned);
};

void __fastcall FUN_00951910(Source *);
// Inserts an entry into a hash table, relocating an existing entry when
// necessary.
// FUNCTION: 0x00958600
void Hash::FUN_00958600(Input *input, volatile unsigned hash)
{
    Source temp;
    volatile unsigned unused = 0;
    if (!table)
        FUN_009563F0(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_009563F0(table->mask * 2 + 2);
    Table *current = *(Table *volatile *)&table;
    unsigned index = hash;
    index &= current->mask;
    ++current->count;
    Table *t = table;
    Object *entry = &t->entries[index];
    if (entry->next == 0xfffffffe)
    {
        temp.FUN_00952090(input);
        entry->FUN_00953840(&temp, -1);
        FUN_00951910(&temp);
        return;
    }
    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != 0xfffffffe);
    Object *freeEntry = &t->entries[freeIndex];
    unsigned home = entry->ref->hash & t->mask;
    if (home == index)
    {
        if (freeEntry)
            freeEntry->FUN_009537F0(entry);
        RefObj *ref = *input->ref;
        ++ref->count;
        RefObj *old = entry->ref;
        if (--old->count == 0)
            old->FUN_009802B0();
        entry->ref = ref;
        entry->value.Assign(*input->value);
        entry->next = freeIndex;
    }
    else
    {
        Object *prev = &t->entries[home];
        while (prev->next != index)
            prev = &t->entries[prev->next];
        if (freeEntry)
            freeEntry->FUN_009537F0(entry);
        prev->next = freeIndex;
        RefObj *ref = *input->ref;
        ++ref->count;
        RefObj *old = entry->ref;
        if (--old->count == 0)
            old->FUN_009802B0();
        entry->ref = ref;
        entry->value.Assign(*input->value);
        entry->next = -1;
    }
}
