#include <new>
struct RefObj
{
    int pad[3];
    int refs;
    unsigned hash;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type, flags;
    short pad;
    int data[3];
    void FUN_00982A50(const Value &);
    void FUN_00983360();
    __forceinline Value(const Value &v)
    {
        FUN_00982A50(v);
        flags = v.flags;
    }
};
struct RefPtr
{
    RefObj *p;
};
struct Src
{
    RefPtr *ptr;
    Value *sub;
};
struct TempRef
{
    RefObj *p;
    __forceinline TempRef(RefObj *r) : p(r)
    {
        ++p->refs;
    }
};
struct Temp
{
    TempRef ref;
    Value val;
    __forceinline Temp(const Src &s) : ref(s.ptr->p), val(*s.sub)
    {
    }
};
struct Holder
{
    RefObj *ptr;
    Value sub;
    void Set(const Src &);
    __forceinline Holder(const Temp &t) : ptr(t.ref.p), sub((++t.ref.p->refs, t.val))
    {
    }
};
struct Obj
{
    int next;
    Holder value;
    Obj(const Obj &) throw();
};
struct Table
{
    unsigned count, mask;
    Obj entries[1];
};
struct Hash
{
    Table *table;
    void FUN_0099BD00(unsigned);
    void FUN_0099C2F0(const Src &, unsigned);
};
// Inserts a value into the hash table, resolving collisions.
// FUNCTION: 0x0099C2F0
void Hash::FUN_0099C2F0(const Src &src, unsigned hash)
{
    volatile int dummy = 0;
    if (!table)
        FUN_0099BD00(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_0099BD00(table->mask * 2 + 2);
    unsigned &h = hash;
    h &= table->mask;
    unsigned index = h;
    ++table->count;
    Table *t = table;
    Obj *entry = &t->entries[index];
    if (entry->next == -2)
    {
        Temp temp(src);
        entry->next = -1;
        entry->value.Holder::Holder(temp);
        if (temp.val.type >= 5)
            temp.val.FUN_00983360();
        RefObj *r = temp.ref.p;
        --r->refs;
        if (r->refs == 0)
            r->FUN_009802B0();
    }
    else
    {
        unsigned freeIndex = index;
        do
        {
            freeIndex = (freeIndex + 1) & t->mask;
        } while (t->entries[freeIndex].next != -2);
        Obj *dest = &t->entries[freeIndex];
        unsigned home = entry->value.ptr->hash & t->mask;
        Holder *holder = &entry->value;
        if (home == index)
        {
            if (dest)
                new (dest) Obj(*entry);
            holder->Set(src);
            entry->next = freeIndex;
        }
        else
        {
            Obj *prev = &t->entries[home];
            while (prev->next != index)
                prev = &t->entries[prev->next];
            if (dest)
                new (dest) Obj(*entry);
            prev->next = freeIndex;
            holder->Set(src);
            entry->next = -1;
        }
    }
}
