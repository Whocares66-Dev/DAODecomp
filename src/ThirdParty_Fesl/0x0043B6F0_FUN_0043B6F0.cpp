#include <string.h>
struct State
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
State *FUN_0041E260();
namespace Physics
{
struct MemoryReadStream
{
    const char *vfunction8(const char *);
    void *FUN_0041CE80(unsigned, int);
};
} // namespace Physics
namespace Fesl
{
struct FeslDate
{
    FeslDate *next;
    FeslDate *prev;
    Physics::MemoryReadStream allocator;
    ~FeslDate();
};
} // namespace Fesl
struct Entry
{
    char pad[0x28];
    char name[0x24];
    int type;
    char tail[0x14];
};
struct FeslObject
{
    int vtable;
    union {
        int name[8];
        char nameByte;
    };
    union {
        int b[8];
        char bByte;
    };
    union {
        int c[8];
        char cByte;
    };
    __int64 time;
    int one, other, index;
    int vtable2;
    void *next;
    void *prev;
    int stream;
    int pad88[1];
};
struct Date
{
    __int64 time;
    int one, other;
    __forceinline Date(__int64 t) : time(t), one(1)
    {
    }
};
FeslObject *__fastcall FUN_00439480(FeslObject *, void *, const FeslObject *);
struct Context
{
    int FUN_0043A2D0();
};
struct Result
{
    char pad[0x40];
    char *begin;
    char *end;
};
struct FeslLookup
{
    Result *FUN_00439C00(const char *);
};
struct Clock
{
    virtual void f0();
    virtual void f1();
    virtual __int64 f2();
};
struct Service
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual Clock *f10();
};
struct Manager
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual FeslLookup *f15();
    virtual void f16();
    virtual void f17();
    virtual Service *f18();
};
extern Manager *DAT_00C1D9E4;
extern int DAT_00AE56C0, DAT_00AE5674;
struct Derived
{
    ~Derived() throw();
};
struct Node
{
    Node *next;
    Node *prev;
    FeslObject obj;
};
struct Owner
{
    char pad[0x74];
    Fesl::FeslDate list;
    char pad80[0x60];
    Entry *begin;
    Entry *end;
    void FUN_0043B6F0();
};
// Rebuilds the list from eligible entries.
// FUNCTION: 0x0043B6F0
void Owner::FUN_0043B6F0()
{
    Owner *self = this;
    if (!FUN_0041E260())
        return;
    if (FUN_0041E260()->f2() != 5 && FUN_0041E260()->f2() != 4)
        return;
    Fesl::FeslDate *head = &list;
    head->~FeslDate();
    head->next = head;
    head->prev = head;
    for (Entry *p = begin; p != self->end; ++p)
    {
        if (p->type == 1)
        {
            FeslObject obj;
            obj.vtable = (int)&DAT_00AE56C0;
            obj.time = 0;
            obj.one = 0;
            obj.vtable2 = (int)&DAT_00AE5674;
            memset(&obj.next, 0, 8);
            ((Physics::MemoryReadStream *)&obj.stream)->vfunction8("EASTL list");
            obj.next = &obj.next;
            obj.prev = obj.next;
            obj.nameByte = 0;
            obj.bByte = 0;
            obj.cByte = 0;
            obj.index = -1;
            if (!p->name)
                obj.nameByte = 0;
            else
                strncpy((char *)obj.name, p->name, 32);
            __int64 ticks = DAT_00C1D9E4->f18()->f10()->f2();
            *(Date *)&obj.time = Date(ticks);
            int i = ((Context *)&obj)->FUN_0043A2D0();
            FeslLookup *lookup = DAT_00C1D9E4->f15();
            Result *r = lookup->FUN_00439C00((char *)obj.name);
            if (i >= 0 && i < (r->end - r->begin) / 0x88)
                obj.index = i;
            Node *n = (Node *)head->allocator.FUN_0041CE80(0x98, 0);
            FeslObject *target = &n->obj;
            if (target != 0)
                FUN_00439480(target, &obj, &obj);
            n->next = (Node *)head;
            n->prev = (Node *)head->prev;
            *(Node **)head->prev = n;
            head->prev = (Fesl::FeslDate *)n;
            ((Derived *)&obj)->~Derived();
        }
    }
}
