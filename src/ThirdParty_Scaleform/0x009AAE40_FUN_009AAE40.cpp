struct Handle
{
    int unk0;
    void *unk4;
    unsigned unk8;
    bool FUN_009A9C50(const Handle &);
};
struct Value
{
    unsigned next;
    Handle handle;
    int unk10;
};
struct TableData
{
    int count;
    unsigned mask;
    Value entries[1];
};

void __fastcall FUN_009A9CB0(int *);
Value *__fastcall FUN_009A9CE0(Value *, void *, const Value *);
// Removes a matching handle from a chained hash table.
// FUNCTION: 0x009AAE40
void __fastcall FUN_009AAE40(TableData **self, void *, const Handle *key)
{
    TableData *t = *self;
    if (!t)
        return;
    unsigned index = key->unk8 & t->mask;
    unsigned current = index;
    Value *v = &t->entries[current];
    if (v->next == -2 || (v->handle.unk8 & t->mask) != current)
        return;
    volatile unsigned original = current;
    unsigned prev = -1;
    while ((*(volatile unsigned *)&t->mask & v->handle.unk8) != *(unsigned *)&original || !v->handle.FUN_009A9C50(*key))
    {
        prev = current;
        current = v->next;
        if (current == -1)
            return;
        t = *self;
        v = &t->entries[current];
    }
    if (*(unsigned *)&original == current)
    {
        if (v->next != -1)
        {
            Value *next = &(*self)->entries[v->next];
            FUN_009A9CB0((int *)v);
            ((Value * (__thiscall *)(Value *, const Value *)) FUN_009A9CE0)(v, next);
            v = next;
        }
    }
    else
    {
        (*self)->entries[prev].next = v->next;
    }
    FUN_009A9CB0((int *)v);
    --(*self)->count;
}
