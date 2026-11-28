// Appends and initializes an entry when needed, then forwards the current
// entry.
struct ItemArray
{
    int *items;
    int count;
    void FUN_00947970(int newCount);
};

struct RecordCollection
{
    int pad[26];
    ItemArray array;
};
__forceinline ItemArray *GetArray(RecordCollection *c)
{
    return &c->array;
}

struct Entry
{
    void FUN_009CFA20(void *source);
};

struct Owner
{
    int pad0[4];
    RecordCollection *collection;
    int pad14[2];
    int lastCount;
    int pad20[27];
    unsigned char pad8c;
    unsigned char initialized;
};

void __fastcall FUN_009CEF90(Owner *self);

// FUNCTION: 0x009DBAF0
void __fastcall FUN_009DBAF0(Owner *self)
{
    if (!self->initialized)
    {
        RecordCollection *c = self->collection;
        ItemArray *a = GetArray(c);
        int n = a->count + 1;
        a->FUN_00947970(n);
        Entry *entry = (Entry *)((char *)a->items + n * 0x18 - 0x18);
        entry->FUN_009CFA20((char *)self + 0x74);
        self->lastCount = c->array.count;
    }
    RecordCollection *c = self->collection;
    Entry *entry = (Entry *)((char *)*(int **)((char *)c + 0x68) + c->array.count * 0x18 - 0x18);
    FUN_009CEF90((Owner *)entry);
}
