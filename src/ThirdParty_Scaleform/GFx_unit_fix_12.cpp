#include <windows.h>
#include <new>
#include <stddef.h>
#include "gfx/GRefCount.h"
#include "GASEnvironment.h"    // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)

struct GASValue
{
    unsigned char tag;
    int value;
    int unk8[2];
    GASValue(int *) throw();
    GASValue *FUN_00982C00(GRefCountBaseImpl *);
    void DropRefs();
};

// From src/ThirdParty_Scaleform/0x009BBD00_FUN_009BBD00.cpp
struct StringData
{
    unsigned length, capacity;
    volatile LONG refs;
    char text[1];

    __forceinline void Release()
    {
        if (InterlockedExchangeAdd(&refs, -1) - 1 == 0)
            GMemory::Free(this);
    }
};

struct RCPtr
{
    StringData *data;
    RCPtr *FUN_0090F2A0(const char *);
};
RCPtr *__fastcall FUN_0090F280(RCPtr *);

class PathTarget
{
  public:
    void FUN_0097B3D0(RCPtr *);
};

struct Progress
{
    unsigned loaded, total;
};

struct Table
{
    Progress *FUN_009BB230(const RCPtr &);
    void FUN_009BBC70(const RCPtr &, const Progress &);
};

struct StackCursor
{
    GASValue *current;
    GASValue *start;
    GASValue *end;
    GASValue *previous;
    void *blockArray;
    int blocks;
};
void __fastcall FUN_00925520(StackCursor *);
void __fastcall FUN_00938630(StackCursor *);

struct StringEntry
{
    int pad0[3];
    int refs;
    void FUN_009802B0();
};
StringEntry *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
typedef StringEntry *(__thiscall *InternString)(unsigned **, const char *, int, unsigned);

class GASObjectInterface;
void __cdecl FUN_009A44B0(GASEnvironment *, GASObjectInterface *, StringEntry **, int, int);

struct GASMovieClipLoader
{
    char pad0[0x30];
    Table table;
    void NotifyOnLoadProgress(GASEnvironment *, GRefCountBaseImpl *, unsigned, unsigned);
};

__forceinline void DispatchProgress(GASEnvironment *env, GASObjectInterface *object, int topIndex,
                                    StringEntry *eventName)
{
    ++eventName->refs;
    FUN_009A44B0(env, object, &eventName, 3, topIndex);
    StringEntry *entry = eventName;
    --entry->refs;
    if (entry->refs == 0)
        entry->FUN_009802B0();
}

// Updates the target's byte counts and dispatches onLoadProgress(target,
// loaded, total).
// FUNCTION: 0x009BBD00
void GASMovieClipLoader::NotifyOnLoadProgress(GASEnvironment *env, GRefCountBaseImpl *target, unsigned loaded,
                                              unsigned total)
{
    if (target)
    {
        RCPtr path;
        FUN_0090F280(&path);
        reinterpret_cast<PathTarget *>(target)->FUN_0097B3D0(&path);
        Table *progressTable;
        Progress *value;
        {
            RCPtr key;
            key.FUN_0090F2A0(path.data->text);
            progressTable = &table;
            value = progressTable->FUN_009BB230(key);
            key.data->Release();
        }
        if (value)
        {
            value->loaded = loaded;
            value->total = total;
        }
        else
        {
            Progress progress = {loaded, total};
            progressTable->FUN_009BBC70(path, progress);
        }
        path.data->Release();
    }

    StackCursor *stack = reinterpret_cast<StackCursor *>(&env->stack.pad[0]);
    if (++stack->current >= stack->end)
        FUN_00925520(stack);
    if (stack->current)
    {
        GASValue *value = stack->current;
        value->tag = 4;
        value->value = total;
    }
    if (++stack->current >= stack->end)
        FUN_00925520(stack);
    if (stack->current)
    {
        GASValue *value = stack->current;
        value->tag = 4;
        value->value = loaded;
    }
    if (++stack->current >= stack->end)
        FUN_00925520(stack);
    if (stack->current)
        stack->current->FUN_00982C00(target);

    GASObjectInterface *object =
        this ? reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(this) + 0x10) : 0;
    char *context = reinterpret_cast<char *>(env->unk78);
    int topIndex = (stack->current - stack->start) - 32 + stack->blocks * 32;
    DispatchProgress(env, object, topIndex,
                     reinterpret_cast<InternString>(FUN_00980310)(reinterpret_cast<unsigned **>(context + 0x23c),
                                                                  "onLoadProgress", 14, 0));
    FUN_00938630(stack);
}

// From src/ThirdParty_Scaleform/0x009BD0A0_FUN_009BD0A0.cpp
// Candidate for 0x009BD0A0 FUN_009BD0A0. Check: python tools/daocheck.py <this
// file> Put the declarations it needs above (classes, callees, globals), then
// the function.

struct GASLoadVarsObject
{
    int pad0;
    unsigned unk4;
    unsigned unk8;
    GASLoadVarsObject(int arg) throw();
};
void *__stdcall Alloc(unsigned int size);

// FUNCTION: 0x009BD0A0
GASLoadVarsObject *__stdcall FUN_009BD0A0(int arg)
{
    GASLoadVarsObject *p = (GASLoadVarsObject *)Alloc(0x40);
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GASLoadVarsObject(arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009BE430_FUN_009BE430.cpp
struct GASValue;
struct Holder
{
    int unk0;
    GASValue *unk4;
};
// FUNCTION: 0x009BE430
void FUN_009BE430(Holder *holder)
{
    GASValue *p = holder->unk4;
    p->DropRefs();
    p->tag = 1;
}

// From src/ThirdParty_Scaleform/0x009BF040_FUN_009BF040.cpp
struct GFxCharacterHandle
{
    int refs;
    ~GFxCharacterHandle();
};
struct RefCount
{
    int count;
    RefCount *FUN_0097DC20();
};
struct RefThingCtor
{
    unsigned char tag;
    int pad[3];
    RefThingCtor *FUN_00982C00(RefCount *);
};
struct Value_9BF040
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int value;
    int pad4, pad5;
    void FUN_00983360();
    void FUN_00983480(const Value_9BF040 *);
};
void __fastcall FUN_00983480(Value_9BF040 *, void *, const Value_9BF040 *);
struct GFxArrayData_9BF040
{
    Value_9BF040 *data;
    unsigned size, capacity;
    void FUN_00924320(unsigned);
};
struct Tail
{
    void FUN_00924FF0(const GFxArrayData_9BF040 &);
};
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(void *, int);
};
struct Object
{
    char pad[8];
    Dispatch *table;
};
struct Action
{
    int unk0, type;
    GFxCharacterHandle *pair;
    Object *object;
    char pad[28];
    void (*callback)();
    Tail tail;
};
struct GFxMovieRoot
{
    struct ActionQueueType
    {
        Action *InsertEntry(int);
    };
};
struct LookupData
{
    RefCount *FUN_0094E080(int);
};
struct Root
{
    char pad[0xa18];
    GFxMovieRoot::ActionQueueType actionQueue;
};
Root *__fastcall FUN_00930D10(char *);
void FUN_009BE3E0();
// Queues an action with two supplied values.
// FUNCTION: 0x009BF040
void __cdecl FUN_009BF040(char *object, RefCount *ref, int value)
{
    GFxArrayData_9BF040 a = {0, 0, 0};
    Value_9BF040 v;
    if (ref)
    {
        RefThingCtor *p = ((RefThingCtor *)&v)->FUN_00982C00(ref);
        a.FUN_00924320(1);
        a.data->FUN_00983480((Value_9BF040 *)p);
    }
    else
    {
        v.type = 1;
        a.FUN_00924320(1);
        a.data->FUN_00983480(&v);
    }
    if (v.type >= 5)
        v.FUN_00983360();
    v.type = 4;
    v.value = value;
    unsigned n = a.size + 1;
    a.FUN_00924320(n);
    a.data[n - 1].FUN_00983480(&v);
    if (v.type >= 5)
        v.FUN_00983360();
    Root *root = FUN_00930D10(object);
    Action *action = root->actionQueue.InsertEntry(4);
    RefCount *r = ((LookupData *)FUN_00930D10(object))->FUN_0094E080(0);
    action->type = 4;
    r = r->FUN_0097DC20();
    if (r)
        ++r->count;
    GFxCharacterHandle *old = action->pair;
    if (old && --old->refs <= 0)
    {
        old->~GFxCharacterHandle();
        GMemory::Free(old);
    }
    *(GFxCharacterHandle *volatile *)&action->pair = (GFxCharacterHandle *)r;
    Object *obj = *(Object *volatile *)&action->object;
    if (obj)
        obj->table->release(obj, 0);
    Object **op = &action->object;
    *op = 0;
    action->callback = FUN_009BE3E0;
    action->tail.FUN_00924FF0(a);
    a.FUN_00924320(0);
    if (a.data)
        GMemory::Free(a.data);
}
