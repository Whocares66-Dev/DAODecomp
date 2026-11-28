namespace GMemory
{
void __stdcall Free(void *);
}
struct EntryObject
{
    virtual void unk0();
    virtual void unk4(int, int, int, int);
    virtual void unk8(int, int, int, int);
    int unk4field;
    void *unk8field;
};
struct Ref
{
    int count;
    char flag;
};
struct Entry
{
    Ref *ref;
    EntryObject *object;
};
struct Context
{
    char pad[0x67c];
    Entry *entries;
    unsigned count;
};
typedef void(__fastcall *Fn)(EntryObject *, int);
typedef void(__thiscall *Fn0)(EntryObject *);
// Dispatches an event to each live entry, releasing expired references.
// FUNCTION: 0x009B3DE0
void __fastcall FUN_009B3DE0(Context *self, void *, int a, short b, int c, int d, int kind)
{
    unsigned count = self->count;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *e = &self->entries[i];
        if (e->object && !e->ref->flag)
        {
            Ref *ref = e->ref;
            if (ref && --ref->count == 0)
                GMemory::Free(ref);
            e->ref = 0;
            e->object = 0;
        }
        EntryObject *p = e->object;
        if (p)
        {
            ((Fn0 *)((void **)p->unk8field))[0](p);
            ((Fn0 *)((void **)p->unk8field))[0](p);
            ((Fn *)((void **)p->unk8field))[1](p, 0);
            if (kind == 5)
                p->unk4(a, b, c, d);
            else if (kind == 6)
            {
                typedef void(__thiscall * Call)(EntryObject *, int, int, int, int);
                Call f = (*(Call **)p)[2];
                f(p, a, b, (volatile int &)c, d);
            }
            ((Fn *)((void **)p->unk8field))[1](p, 0);
        }
    }
}
