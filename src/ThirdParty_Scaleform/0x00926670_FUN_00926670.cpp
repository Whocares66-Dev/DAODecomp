#include <intrin.h>
#include <math.h>
namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct RefObj
{
    int a, b, c, ref;
    unsigned hash;
    void FUN_009802B0();
};
struct Obj;
typedef void(__fastcall *ReleaseFn)(Obj *, int);
struct Vt
{
    int unk0;
    ReleaseFn release;
};
struct Obj
{
    int a, b;
    Vt *vt;
};
struct Value
{
    RefObj *node;
    int unk8;
    Obj *obj;
};
struct Entry
{
    int key;
    Value value;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct Holder
{
    Table *table;
    void FUN_00926670(unsigned size);
    void FUN_009272E0(RefObj **, unsigned);
};
void __fastcall FUN_00924890(Holder *);
// Resizes a hash table and moves its live entries.
// FUNCTION: 0x00926670
void Holder::FUN_00926670(unsigned size)
{
    if (size <= 0)
    {
        FUN_00924890(this);
        return;
    }
    unsigned capacity;
    if (size < 8)
        capacity = 8;
    else
    {
        float f = (float)log((float)(size - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        capacity = 1 << (unsigned)f;
    }
    Holder next;
    next.table = 0;
    next.table = (Table *)GMemory::Alloc(capacity * 16 + 8);
    next.table->count = 0;
    next.table->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i)
        next.table->entries[i].key = -2;
    if (table)
    {
        unsigned m = table->mask;
        _ReadBarrier();
        unsigned n = m + 1;
        unsigned i = 0;
        do
        {
            Entry *e = &table->entries[i];
            if (e->key != -2)
            {
                Value *v = &e->value;
                next.FUN_009272E0(&v->node, v->node->hash);
                Obj *obj = v->obj;
                if (obj)
                    obj->vt->release(obj, 0);
                RefObj *node = v->node;
                if (--node->ref == 0)
                    node->FUN_009802B0();
                e->key = -2;
            }
            ++i;
        } while (--n);
        GMemory::Free(table);
    }
    table = next.table;
    next.table = 0;
    FUN_00924890(&next);
}
