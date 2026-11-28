#include <windows.h>

struct Entry
{
    unsigned next;
    unsigned *key;
    unsigned pad[2];
};
struct Table
{
    Entry *entries;
    unsigned mask;
};

// Searches a hash chain for the supplied key.
// From src/ThirdParty_Scaleform/0x00935C50_FUN_00935C50.cpp
// FUNCTION: 0x00935C50
unsigned __fastcall FUN_00935C50(Table **self, void *, unsigned **key, unsigned index)
{
    unsigned result = index;
    Table *t = *(Table *volatile *)self;
    Entry *e = (Entry *)((char *)t + result * 16 + 8);

    if (e->next == -2 || (e->key[4] & t->mask) != index)
        return -1;
    while ((e->key[4] & t->mask) != index || e->key != *key)
    {
        result = e->next;
        if (result == -1)
            return -1;
        e = (Entry *)((char *)t + result * 16 + 8);
    }
    return result;
}

struct RefObj
{
    int pad[3];
    int refCount;
    void FUN_009802B0() throw();
    void Release() throw()
    {
        refCount -= 1;
        if (refCount == 0)
        {
            FUN_009802B0();
        }
    }
};

struct FUN_009804B0Receiver
{
    int FUN_009804B0(const char *text) throw();
};

struct Obj78
{
    int pad[0x23c / 4];
    FUN_009804B0Receiver recv;
};

struct GFxHolder;

struct State
{
    int pad[3];
    bool FUN_00980ED0(int param) throw();
};

void __fastcall FUN_00980BF0(State *state) throw();

struct GASValue
{
    unsigned char type;
    unsigned char pad1;
    unsigned char pad2;
    unsigned char pad3;
    int pad[3];

    GASValue() throw()
    {
        type = 0;
    }
    ~GASValue() throw()
    {
        if (type >= 5)
        {
            FUN_00983360();
        }
    }

    GASValue *FUN_00983020(GASValue *dst, unsigned int flags) throw();
    int FUN_00983240(int param) throw();
    void FUN_00983360() throw();
};

struct GFxHolder
{
    int pad[0x78 / 4];
    Obj78 *obj78;

    bool FUN_0093D7E0(RefObj **a, GASValue *b, int c, void **d, GASValue *e, int f) throw();
};

void __cdecl FUN_009333D0(GFxHolder *holder, const char *format, ...) throw();
bool FUN_009376C0(GASValue *value, GASValue *result, void *object, GFxHolder *holder, int a, int b,
                  const char *c) throw();

// Resolves and invokes a named method.
// From src/ThirdParty_Scaleform/0x0093DC70_FUN_0093DC70.cpp
// FUNCTION: 0x0093DC70
bool FUN_0093DC70(const char *methodName, GASValue *result, void *object, GFxHolder *holder, int a, int b)
{
    if (!methodName || *methodName == '\0')
    {
        return false;
    }

    void *local10 = 0;
    GASValue local30;
    GASValue local20;

    Obj78 *obj = holder->obj78;
    RefObj *refObj = (RefObj *)obj->recv.FUN_009804B0(methodName);
    refObj->refCount += 1;

    bool notFound = !holder->FUN_0093D7E0(&refObj, &local30, 0, &local10, &local20, 0);
    refObj->Release();

    if (notFound)
    {
        FUN_009333D0(holder, "Error: Can't find method '%s' to invoke.\n", methodName);
        return false;
    }

    State state;
    local30.FUN_00983020((GASValue *)&state, (unsigned int)holder);
    if (state.FUN_00980ED0(0))
    {
        FUN_009333D0(holder, "Error: Invoked method '%s' is not a function\n", methodName);
        FUN_00980BF0(&state);
        return false;
    }

    if (local20.type == 7 || local20.type == 6)
    {
        object = (void *)local20.FUN_00983240((int)holder);
    }
    else if (local10 != 0)
    {
        object = (char *)local10 + 0x6c;
    }

    bool ok = FUN_009376C0(&local30, result, object, holder, a, b, methodName);
    FUN_00980BF0(&state);
    return ok;
}

void __fastcall FUN_00980BF0(State *state) throw();

void __cdecl FUN_009333D0(GFxHolder *holder, const char *format, ...) throw();
bool FUN_00934040(GASValue *value, GASValue *result, void *object, GFxHolder *holder, int a, int b, int c) throw();

// From src/ThirdParty_Scaleform/0x0093DDF0_FUN_0093DDF0.cpp
// FUNCTION: 0x0093DDF0
bool FUN_0093DDF0(const char *methodName, GASValue *result, void *object, GFxHolder *holder, int a, int b)
{
    if (!methodName || *methodName == '\0')
    {
        return false;
    }

    void *local10 = 0;
    GASValue local30;
    GASValue local20;

    Obj78 *obj = holder->obj78;
    RefObj *refObj = (RefObj *)obj->recv.FUN_009804B0(methodName);
    refObj->refCount += 1;

    bool notFound = !holder->FUN_0093D7E0(&refObj, &local30, 0, &local10, &local20, 0);
    refObj->Release();

    if (notFound)
    {
        FUN_009333D0(holder, "Error: Can't find method '%s' to invoke.\n", methodName);
        return false;
    }

    State state;
    local30.FUN_00983020((GASValue *)&state, (unsigned int)holder);
    if (state.FUN_00980ED0(0))
    {
        FUN_009333D0(holder, "Error: Invoked method '%s' is not a function\n", methodName);
        FUN_00980BF0(&state);
        return false;
    }

    if (local20.type == 7 || local20.type == 6)
    {
        object = (void *)local20.FUN_00983240((int)holder);
    }
    else if (local10 != 0)
    {
        object = (char *)local10 + 0x6c;
    }

    bool ok = FUN_00934040(&local30, result, object, holder, a, b, (int)methodName);
    FUN_00980BF0(&state);
    return ok;
}

namespace GMemory
{
void __stdcall Free(void *) throw();
}
struct Data
{
    unsigned flags;
    int unk4;
    LONG refs;
    char text[1];
};
struct Object
{
    Data *data;
    Object()
    {
    }
    __forceinline ~Object() throw()
    {
        Data *d = data;
        if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0)
            GMemory::Free(d);
    }
    unsigned FUN_0090EEA0() throw();
    Object *FUN_0090FB90(Object *, unsigned, unsigned) throw();
    Object FUN_0090FCC0() throw();
    bool FUN_0091F8C0(const char *) throw();
};
struct Link
{
    int pad[3];
    Object text;
};
struct Result;
struct Resource
{
    void *v0;
    void(__fastcall *v1)(Result *, int);
};
struct Result
{
    int pad[2];
    Resource *resource;
};
struct Manager;
struct Ref
{
    Result *ptr;
    Ref() throw()
    {
    }
    __forceinline Ref &resolve(Manager &, int) throw();
    __forceinline Ref(Result *p) throw() : ptr(p)
    {
    }
    __forceinline ~Ref() throw()
    {
        if (ptr)
            ptr->resource->v1(ptr, 0);
    }
    operator bool() const
    {
        return ptr != 0;
    }
};
struct Manager
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Result *get(int);
};
struct LinkHolder
{
    int pad[4];
    Manager manager;
    void FUN_0094D510(int *);
    void FUN_00954080(Link *);
    void FUN_00954470(Link *);
    __forceinline bool CanUse(Link *, bool) throw();
};
__forceinline Ref &Ref::resolve(Manager &m, int i) throw()
{
    ptr = m.get(i);
    return *this;
}
__forceinline bool LinkHolder::CanUse(Link *link, bool image) throw()
{
    return link->text.FUN_0090EEA0() > 0 && !image && Ref().resolve(manager, 0x16);
}
// Routes a link according to its image prefix and resource availability.
// From src/ThirdParty_Scaleform/0x00954470_FUN_00954470.cpp
// FUNCTION: 0x00954470
void LinkHolder::FUN_00954470(Link *link)
{
    if (!link)
        return;
    bool image = false;
    if (link->text.FUN_0090EEA0() > 0 && (link->text.data->text[0] == 'i' || link->text.data->text[0] == 'I'))
    {
        Object lower = link->text.FUN_0090FCC0();
        if (lower.FUN_0090FB90(&Object(), 0, 6)->FUN_0091F8C0("img://") ||
            lower.FUN_0090FB90(&Object(), 0, 8)->FUN_0091F8C0("imgps://"))
            image = true;
    }
    bool use = CanUse(link, image);
    if (use)
        FUN_00954080(link);
    else
        FUN_0094D510((int *)link);
}
