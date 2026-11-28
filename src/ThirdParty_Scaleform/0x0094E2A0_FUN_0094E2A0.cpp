#include <windows.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct Ref
{
    int a, b;
    long count;
};
__forceinline void Release(Ref *p)
{
    if (InterlockedExchangeAdd(&p->count, -1) - 1 == 0)
        GMemory::Free(p);
}
struct Value
{
    int type;
    Ref *ref;
    Ref *other;
};
struct RefPtr
{
    Ref *ptr;
    int FUN_0090EEA0();
};
struct Interface;
typedef void(__thiscall *Method)(Interface *, unsigned, int);
struct InterfaceTable
{
    void *f0;
    void(__thiscall *f1)(Interface *, void *, int);
    Method f2;
};
struct Interface
{
    InterfaceTable *table;
};
struct Context
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual unsigned f5c();
};
struct Field
{
    int FUN_00983120(unsigned);
};
struct Object
{
    char pad[12];
    RefPtr ref;
    char pad10[44];
    Field unk3c;
    char pad40[12];
    Interface *unk4c;
};
struct Data
{
    char pad[16];
    int *unk10;
    void FUN_0091DDC0(Object **, Value *);
};
int **__fastcall FUN_0090F280(int **);
struct Owner
{
    char pad[36];
    Context *unk24;
    void FUN_0094E2A0(Object *, Data *, Ref **);
};
// Processes values and forwards the resulting data to the associated interface.
// FUNCTION: 0x0094E2A0
void Owner::FUN_0094E2A0(Object *obj, Data *data, Ref **input)
{
    Object *const original = obj;
    if (original->ref.FUN_0090EEA0())
    {
        Value v;
        v.type = 5;
        v.ref = original->ref.ptr;
        InterlockedExchangeAdd(&v.ref->count, 1);
        v.other = *input;
        InterlockedExchangeAdd(&v.other->count, 1);
        FUN_0090F280((int **)&obj);
        data->FUN_0091DDC0(&obj, &v);
        original->unk4c->table->f1(original->unk4c, (char *)obj + 12, data->unk10[4]);
        unsigned n = unk24->f5c();
        Interface *target = original->unk4c;
        Method *slot = &target->table->f2;
        int value = original->unk3c.FUN_00983120(n);
        (*slot)(target, n, value);
        Release((Ref *)obj);
        Release(v.other);
        Release(v.ref);
    }
}
