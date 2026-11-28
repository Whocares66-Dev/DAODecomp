#include "gfx/GMemory.h"
#include <windows.h>
#include <new>

struct GFxCharacterHandle;
struct Ref;
struct RCPtr;
struct Object_955550;
struct RefObj
{
    char pad[12];
    int count;
    void FUN_009802B0() throw();
    __forceinline void Release() throw()
    {
        --count;
        if (count == 0)
            FUN_009802B0();
    }
};

// From src/ThirdParty_Scaleform/0x00955770_FUN_00955770.cpp (types shared by this unit)
struct Data_955770
{
    int unk0, unk4;
    volatile LONG refs;
};
struct Object_955770
{
    Data_955770 *p;
    void FUN_0090F2A0(const char *) throw();
};
struct RCPtr_955770
{
    Data_955770 *p;
    __forceinline RCPtr_955770(const char *s) throw()
    {
        ((Object_955770 *)this)->FUN_0090F2A0(s);
    }
    ~RCPtr_955770() throw()
    {
        Data_955770 *q = p;
        if (InterlockedExchangeAdd(&q->refs, -1) - 1 == 0)
            GMemory::Free(q);
    }
};
int **__fastcall FUN_0090F280(int **) throw();
struct Object_955550;
struct GASValue
{
    char pad[16];
    __forceinline GASValue() throw()
    {
        pad[0] = 0;
    }
    void FUN_00984200(Object_955550 *);
    void FUN_00984200(Object_955770 *);
};
struct MemberRCPtr
{
    int *p;
    __forceinline MemberRCPtr()
    {
        FUN_0090F280(&p);
    }
};
struct FUN_0094F470_t
{
    static __forceinline void *operator new(unsigned n) throw()
    {
        return GMemory::Alloc(n);
    }
    int unk0, unk4, unk8;
    MemberRCPtr unkC;
    int unk10;
    GFxCharacterHandle *unk14;
    char unk18;
    char pad19[3];
    GASValue unk1C;
    GASValue unk2C;
    GASValue unk3C;
    int unk4C;
    GASValue unk50;
    int unk60;
    char unk64;
    void FUN_0094F360(int, GFxCharacterHandle *, int, const RCPtr_955770 &, int, unsigned char) throw();
    FUN_0094F470_t(int, const RCPtr_955770 &, int, bool, char) throw();
    FUN_0094F470_t(int, const Object_955550 &, int, bool, char) throw();
    FUN_0094F470_t *FUN_0094F470(int, const RCPtr &, int, bool, char) throw();
    __forceinline FUN_0094F470_t(int a, GFxCharacterHandle *b, int c, const RCPtr_955770 &d, int e,
                                 unsigned char f) throw()
        : unk14(0), unk4C(0), unk60(0)
    {
        FUN_0094F360(!(d.p + 1), b, c, d, e, f);
    }
};

// From src/ThirdParty_Scaleform/0x009542A0_FUN_009542A0.cpp
struct FUN_009804B0Receiver
{
    RefObj *FUN_009804B0(const char *) throw();
};
struct Object
{
    void *p;
    Object *FUN_0090F2A0(const char *) throw();
};
struct RCPtr
{
    char *p;
};
int **__fastcall FUN_0090F280(int **) throw();
struct Outer
{
    int pad[0x1a8 / 4];
    int unk1A8;
};
struct GASObjectInterface
{
    Outer *ToSprite() throw();
};
struct GFxASCharacter
{
    int pad[0x6c / 4];
    GASObjectInterface inner;
    GFxCharacterHandle *FUN_0097DC20() throw();
};
struct FUN_0094F360_t
{
    int unk0, unk4, unk8;
    int *unkC;
    int unk10;
    GFxCharacterHandle *volatile unk14;
    char unk18;
    char pad19[3];
    char unk1C;
    char pad1D[15];
    char unk2C;
    char pad2D[15];
    volatile char unk3C;
    char pad3D[15];
    volatile int unk4C;
    volatile char unk50;
    char pad51[15];
    volatile int unk60;
    char unk64;
    char pad65[3];
    void FUN_0094F360(int, GFxCharacterHandle *, int, const RCPtr &, int, unsigned char) throw();
};
long __cdecl FUN_0094D430(char *, char **, bool) throw();
unsigned __fastcall FUN_0097B170(void *) throw();
struct ScaleformOwner
{
    int pad0[4];
    void *unk10;
    int pad14[4];
    void *unk24;
    int pad28[0x9ac / 4];
    char *unk9D4;
    GFxASCharacter *FUN_0094D400(void *) throw();
    int FUN_0094D400(const Ref &) throw();
    void FUN_0094D510(void *) throw();
    void FUN_00954080(void *) throw();
    void FUN_009542A0(char *, const char *, int);
};
// Resolves an input name and creates and attaches a link.
// FUNCTION: 0x009542A0
void ScaleformOwner::FUN_009542A0(char *name, const char *text, int arg)
{
    unsigned flags = 0;
    // The string temporary and parsing flag have disjoint lifetimes.
    union {
        Object temp;
        bool sensitive;
    };
    (void *volatile &)temp.p = 0;
    char *manager = (char *volatile &)unk9D4;
    char *original = (char *volatile &)name;
    GFxASCharacter *character;
    {
        name = (char *)((FUN_009804B0Receiver *)(manager + 0x23c))->FUN_009804B0(original);
        RefObj *ref = (RefObj *)name;
        ++ref->count;
        character = FUN_0094D400(&name);
        ref = (RefObj *)name;
        --ref->count;
        if (ref->count == 0)
            ref->FUN_009802B0();
    }
    int index;
    void *link;
    if (character)
    {
        Outer *outer = character->inner.ToSprite();
        if (outer && (index = outer->unk1A8) != -1)
            goto numeric;
        FUN_0094F360_t *p = (FUN_0094F360_t *)GMemory::Alloc(0x68);
        if (p)
        {
            temp.FUN_0090F2A0(text);
            flags |= 1;
            GFxCharacterHandle *result = character->FUN_0097DC20();
            FUN_0090F280(&p->unkC);
            p->unk14 = 0;
            p->unk1C = 0;
            p->unk2C = 0;
            p->unk3C = 0;
            p->unk4C = 0;
            p->unk50 = 0;
            p->unk60 = 0;
            p->FUN_0094F360(4, result, -1, *(RCPtr *)&temp, arg, 0);
        }
        else
            p = 0;
        link = p;
        if (flags & 1)
        {
            char *old = (char *)temp.p;
            if (InterlockedExchangeAdd((LONG *)(old + 8), -1) - 1 == 0)
                GMemory::Free(old);
        }
    }
    else
    {
        name = "";
        sensitive = FUN_0097B170(unk24) > 6;
        index = FUN_0094D430(original, &name, sensitive);
        if (*name || index == -1)
            return;
    numeric:
        FUN_0094F470_t *p = (FUN_0094F470_t *)GMemory::Alloc(0x68);
        if (p)
        {
            ((Object *)&name)->FUN_0090F2A0(text);
            flags |= 2;
            link = p->FUN_0094F470(index, *(RCPtr *)&name, arg, true, 0);
        }
        else
            link = 0;
        if (flags & 2)
        {
            char *old = name;
            if (InterlockedExchangeAdd((LONG *)(old + 8), -1) - 1 == 0)
                GMemory::Free(old);
        }
    }
    if (link)
    {
        typedef void *(__thiscall * Lookup)(void *, int);
        void *found = (*(Lookup **)&unk10)[3](&unk10, 0x16);
        if (found)
        {
            typedef void(__fastcall * Invoke)(void *, int);
            (*(Invoke **)((char *)found + 8))[1](found, 0);
            FUN_00954080(link);
        }
        else
            FUN_0094D510(link);
    }
}

// From src/ThirdParty_Scaleform/0x00955550_FUN_00955550.cpp
struct Data_955550
{
    int a, b;
    volatile LONG refs;
    char text[1];
};
struct Object_955550
{
    Data_955550 *data;
    Object_955550(const char *s) throw()
    {
        FUN_0090F2A0(s);
    }
    Object_955550 *FUN_0090F2A0(const char *) throw();
    __forceinline ~Object_955550() throw()
    {
        Data_955550 *p = data;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
    }
};
struct Ref
{
    RefObj *p;
    Ref() throw()
    {
    }
    __forceinline const Ref &Assign(FUN_009804B0Receiver *, const char *) throw();
    ~Ref() throw()
    {
        p->Release();
    }
};
__forceinline const Ref &Ref::Assign(FUN_009804B0Receiver *r, const char *a) throw()
{
    p = r->FUN_009804B0(a);
    ++p->count;
    return *this;
}
int **__fastcall FUN_0090F280(int **) throw();
struct RCPtr_955550
{
    int *p;
    RCPtr_955550() throw()
    {
        FUN_0090F280(&p);
    }
};
struct ZeroField
{
    int value;
    __forceinline ZeroField() throw() : value(0)
    {
    }
};
struct Link
{
    static __forceinline void *operator new(unsigned n) throw()
    {
        return GMemory::Alloc(n);
    }
    int unk0, unk4, unk8;
    RCPtr_955550 unkC;
    int unk10;
    GFxCharacterHandle *unk14;
    char unk18;
    char pad19[3];
    GASValue value;
    GASValue unk2C;
    GASValue unk3C;
    ZeroField unk4C;
    char unk50;
    char pad51[15];
    int unk60;
    char unk64;
    void FUN_0094F360(int, GFxCharacterHandle *, int, const Object_955550 &, int, unsigned char) throw();
    __forceinline Link(GFxCharacterHandle *result, const Object_955550 &s, int d) throw()
        : unkC(), unk14(0), value(), unk2C(), unk3C(), unk4C(), unk50(0), unk60(0)
    {
        FUN_0094F360(!(s.data->text), (GFxCharacterHandle *)result, -1, s, d, 0);
    }
};
struct LinkHolder
{
    char pad0[0x24];
    void *unk24;
    char pad28[0x9ac];
    char *unk9D4;
    void FUN_00954470(Link *);
    void FUN_00955550(char *, char *, void *, int, Object_955550 *);
};
struct FUN_00934930_t
{
    GFxASCharacter *FUN_00934930(const Ref &, int) throw();
};
unsigned __fastcall FUN_0097B170(void *);
long __cdecl FUN_0094D430(char *, char **, int);
// Creates and registers a link from a character or parsed identifier.
// FUNCTION: 0x00955550
void LinkHolder::FUN_00955550(char *a, char *b, void *c, int d, Object_955550 *e)
{
    GFxASCharacter *ch;
    RefObj *local = 0;
    char *manager = unk9D4;
    ch = c ? ((FUN_00934930_t *)c)->FUN_00934930(Ref().Assign((FUN_009804B0Receiver *)(manager + 0x23c), a), 0)
           : (GFxASCharacter *)((ScaleformOwner *)this)
                 ->FUN_0094D400(Ref().Assign((FUN_009804B0Receiver *)(manager + 0x23c), a));
    Link *link;
    int id;
    if (ch)
    {
        Outer *outer = ch->inner.ToSprite();
        if (outer && (id = outer->unk1A8) != -1)
            goto numeric;
        link = new Link(ch->FUN_0097DC20(), Object_955550(b), d);
    }
    else
    {
        {
            char *end = "";
            union {
                bool flag;
                int bits;
            } sensitive;
            sensitive.flag = FUN_0097B170(unk24) > 6;
            id = FUN_0094D430(a, &end, sensitive.bits);
            if (*end || id == -1)
                return;
        }
    numeric:
        link = (Link *)new FUN_0094F470_t(id, Object_955550(b), d, false, 0);
    }
    if (link)
    {
        link->value.FUN_00984200(e);
        FUN_00954470(link);
    }
}

// From src/ThirdParty_Scaleform/0x00955770_FUN_00955770.cpp
struct Source
{
    char pad[0x6c];
    GASObjectInterface inner;
    GFxCharacterHandle *FUN_0097DC20() throw();
};
struct Manager
{
    void FUN_00954470(FUN_0094F470_t *);
    void FUN_00955770(Source *, const char *, int, Object_955770 *);
};
// Creates an entry for a source and attaches its object.
// FUNCTION: 0x00955770
void Manager::FUN_00955770(Source *source, const char *name, int arg, Object_955770 *object)
{
    if (source == NULL)
    {
        return;
    }
    Outer *outer = source->inner.ToSprite();
    FUN_0094F470_t *entry;
    int index = outer ? outer->unk1A8 : -1;
    if (index == -1)
    {
        entry = new FUN_0094F470_t(0, source->FUN_0097DC20(), -1, RCPtr_955770(name), arg, 0);
    }
    else
    {
        entry = new FUN_0094F470_t(index, RCPtr_955770(name), arg, 0, 0);
    }
    if (entry)
    {
        entry->unk1C.FUN_00984200(object);
        FUN_00954470(entry);
    }
}
