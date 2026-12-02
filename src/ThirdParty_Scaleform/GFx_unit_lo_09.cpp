#include <windows.h>

struct RefObj
{
    int a, b, c;
    int refs;
    void FUN_009802B0();
};
struct Owner
{
    RefObj *control;
    void FUN_009807E0(const char *);
};
struct Entry
{
    int a, b, c;
    int refs;
};
struct Text
{
    int a, b;
    LONG refs;
    char text[1];
};
struct Value
{
    unsigned char type;
    char pad[3];
    Entry *entry;
    void FUN_00983360();
};
struct Context
{
    char pad[0x78];
    char *manager;
};
struct Args
{
    int pad;
    Value *value;
    char pad2[0x10];
    Context *context;
};
struct Object
{
    void **vtable;
    int pad;
    void **release;
};
struct FactoryInterface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual Object *f3(int);
};
struct Factory
{
    char pad[0x10];
    FactoryInterface iface;
};
Factory *__fastcall FUN_00930D10(Context *);
__forceinline Object *GetObject(FactoryInterface *p, void **v)
{
    return ((Object * (__thiscall *)(void *, int)) v[3])(p, 0x1a);
}
Entry *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
namespace GMemory
{
void __stdcall Free(void *);
}
// Retrieves a string from an object and assigns it to the result value.
// From src/ThirdParty_Scaleform/0x00933190_FUN_00933190.cpp
// FUNCTION: 0x00933190
void FUN_00933190(Args *args)
{
    if (args->context)
    {
        Factory *factory = FUN_00930D10(args->context);
        FactoryInterface &iface = factory->iface;
        Object *obj = GetObject(&iface, *(void ***)&iface);
        Owner owner;
        char *manager = args->context->manager;
        owner.control = (RefObj *)((Entry * (__thiscall *)(unsigned **, const char *, int, unsigned))
                                       FUN_00980310)((unsigned **)(manager + 0x23c), "UNKNOWN", 7, 0);
        ++owner.control->refs;
        if (obj)
        {
            Text *text;
            Text **result = ((Text * *(__thiscall *)(Object *, Text **)) obj->vtable[5])(obj, &text);
            owner.FUN_009807E0((*result)->text);
            Text *old = text;
            if (InterlockedExchangeAdd(&old->refs, -1) - 1 == 0)
                GMemory::Free(old);
        }
        Value *value = args->value;
        if (value->type >= 5)
            value->FUN_00983360();
        value->type = 5;
        value->entry = (Entry *)owner.control;
        ++owner.control->refs;
        RefObj *ctrl = owner.control;
        --ctrl->refs;
        int *count = &ctrl->refs;
        if (*count == 0)
            ctrl->FUN_009802B0();
        if (obj)
            ((void(__fastcall *)(Object *, int))obj->release[1])(obj, 0);
    }
}
