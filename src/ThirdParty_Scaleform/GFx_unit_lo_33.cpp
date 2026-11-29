#include <new>

#define GASValue GASFnCallValue
#include "GASFnCall.h" // verified class header (tools/adopt.py)
#undef GASValue
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.
namespace
{
enum InPlace
{
    inPlace
};
} // namespace
__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    __assume(storage != 0); // MakeCall constructs in the caller's stack buffer.
    return storage;
}

struct Log;
struct GASObject;
struct ValueObjectAccess
{
    GASObject *FUN_00983120(Log *);
};
// This legacy dispatch view has a lookup at slot 6; it is not the full
// GASObjectInterface, whose GetMemberRaw lookup occupies slot 13.
struct LegacyLookupView
{
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual bool Lookup(GASEnvironment *, char *, GASValue *);
};
struct GASObject
{
    int pad0[4];
    char iface[8];
};
struct GASFnCall;
struct Wrapper
{
    int a, b, c;
    void FUN_00980CD0(GASFnCall *, int);
};
struct Stack
{
    GASValue *top;
    GASValue *bottom;
    void Pop2();
};
struct Object936F50
{
    void FUN_00936F50(const double *);
};
struct Log
{
    char pad0[8];
    Stack stack;
    char pad10[12];
    int unk1C;
    char pad20[0x58];
    void *unk78;
};
struct Movie
{
    char pad0[0x24];
    void *unk24;
    char pad28[0x8f8];
    struct Entry
    {
        unsigned cursor;
        char rest[44];
    } entries[3];
    char pad9b0[0x1c];
    char unk9CC;
    void FUN_00956C00(unsigned, unsigned);
};
void __fastcall FUN_00980BF0(State *);

__forceinline GASFnCall *MakeCall(GASFnCall *p, int a, GASValue *v, unsigned f, int d, int e)
{
    return ::new (p, inPlace) GASFnCall(a, (GASFnCallValue *)v, f, d, e);
}
bool FUN_009BF6E0(Movie *, unsigned, unsigned);
// Updates the mouse cursor through the movie's script or platform fallback.
// From src/ThirdParty_Scaleform/0x00956C00_FUN_00956C00.cpp
// FUNCTION: 0x00956C00
void Movie::FUN_00956C00(unsigned a, unsigned b)
{
    typedef Log *(__thiscall * GetLog)(void *);
    Log *log = (*(GetLog **)unk24)[23](unk24);
    if (unk9CC && *(unsigned char *)((char *)log->unk78 + 0x294) == 1)
    {
        GASValue v;
        v.type = 0;
        void *p = log->unk78;
        void *obj = *(void **)((char *)p + 0x290);
        if (((GASObjectInterface *)((char *)obj + 0x10))
                ->GetMemberRaw(reinterpret_cast<GASStringContext *>(&log->unk78),
                               *reinterpret_cast<const GASString *>(static_cast<char *>(p) + 0x7c), &v))
        {
            GASObject *result = ((ValueObjectAccess *)&v)->FUN_00983120(log);
            if (result)
            {
                GASValue v2;
                void *target = log->unk78;
                if (((LegacyLookupView *)result->iface)
                        ->Lookup((GASEnvironment *)log, (char *)target + 0x1f4, (v2.type = 0, &v2)))
                {
                    State state;
                    v2.FUN_00983020((GASValue *)&state, (unsigned)log);
                    if (state.a)
                    {
                        GASValue v3;
                        v3.type = 0;
                        double d = (double)a;
                        ((Object936F50 *)log)->FUN_00936F50(&d);
                        d = (double)b;
                        ((Object936F50 *)log)->FUN_00936F50(&d);
                        {
                            struct
                            {
                                int a, b, c, d, e, f, g, h, i;
                            } storage;
                            GASFnCall *call = (GASFnCall *)&storage;
                            ((Wrapper *)&state)
                                ->FUN_00980CD0(MakeCall(call, (int)&v3, &v, (unsigned)log, 2,
                                                        (log->stack.top - log->stack.bottom) + log->unk1C * 32 - 32),
                                               0);
                            call->GASFnCall::~GASFnCall();
                        }
                        log->stack.Pop2();
                        if (v3.type >= 5)
                            v3.FUN_00983360();
                    }
                    FUN_00980BF0(&state);
                }
                if (v2.type >= 5)
                    v2.FUN_00983360();
            }
        }
        if (v.type >= 5)
            v.FUN_00983360();
    }
    else if (b != entries[a].cursor)
        FUN_009BF6E0(this, a, b);
    entries[a].cursor = b;
}

#include <string.h>
#include "MovementPath.h" // verified class header (tools/adopt.py)

struct RefOps
{
    void(__fastcall *addref)(MovementPath *);
    void(__fastcall *release)(MovementPath *, int);
};
struct MovieOps
{
    void *slots[29];
    void(__thiscall *stop)(MovementPath *);
};
struct Entry
{
    int key;
    MovementPath *object;
};
struct ArrayData
{
    Entry *entries;
    unsigned count;
    unsigned capacity;
    void FUN_00951750(unsigned);
};
struct Array
{
    Entry *entries;
    unsigned count;
    unsigned capacity;
    void FUN_00955100(unsigned);
};
struct Data;
void __fastcall FUN_00956DF0(Data *);
__forceinline void ReleaseRef(MovementPath **p)
{
    if (*p)
        (*(RefOps **)((char *)*p + 8))->release(*p, 0);
}
__forceinline void Remove(Array *a, unsigned index)
{
    if (a->count == 1)
        ((ArrayData *)a)->FUN_00951750(0);
    else
    {
        ReleaseRef(&a->entries[index].object);
        memmove(a->entries + index, a->entries + index + 1, (a->count - index - 1) * sizeof(Entry));
        --a->count;
    }
}
class GFxMovieRoot
{
  public:
    char pad0[0x18];
    Array array;
    int unk24;
    char pad28[0xcc];
    float unkF4;
    char padF8[0x8d0];
    bool unk9C8;
    char pad9C9[0x2b];
    int unk9F4;
    void DoActions();
    bool FUN_00957E90(int key);
};
// Removes one or all entries and stops their associated objects.
// From src/ThirdParty_Scaleform/0x00957E90_FUN_00957E90.cpp
// FUNCTION: 0x00957E90
bool GFxMovieRoot::FUN_00957E90(int key)
{
    unsigned zero = 0;
    if (key == zero)
    {
        unk9F4 = zero;
        FUN_00956DF0((Data *)this);
        while (array.count != zero)
        {
            MovementPath *p = array.entries[array.count - 1].object;
            (*(MovieOps **)p)->stop(p);
            DoActions();
            p->ClearWaypoints();
            unsigned index = array.count - 1;
            Remove(&array, index);
        }
        unk24 = zero;
        unkF4 = 0.0833333358168602f;
        unk9C8 = true;
        return true;
    }
    unsigned i = 0;
    if (i >= array.count)
        return false;
    Entry *entries = array.entries;
    Entry *cursor = entries;
    for (; i < array.count; ++i, ++cursor)
    {
        if (cursor->key == key)
        {
            MovementPath *q = entries[i].object;
            if (q)
                (*(RefOps **)((char *)q + 8))->addref(q);
            MovementPath *p = entries[i].object;
            (*(MovieOps **)p)->stop(p);
            DoActions();
            p->ClearWaypoints();
            array.FUN_00955100(i);
            unk9C8 = true;
            (*(RefOps **)((char *)p + 8))->release(p, 0);
            return true;
        }
    }
    return false;
}

struct RefObj
{
    int pad[3];
    int count;
    unsigned hash;
    void FUN_009802B0();
};
struct Holder
{
    int data[5];
    Holder *Assign(const Holder &);
};
struct Input
{
    RefObj **ref;
    Holder *value;
};
struct Source
{
    RefObj *ref;
    Holder value;
    void FUN_00952090(Input *);
};
struct Object
{
    unsigned next;
    RefObj *ref;
    Holder value;
    Object *FUN_009537F0(const Object *);
    Object *FUN_00953840(Source *, int);
};
struct Table
{
    unsigned count, mask;
    Object entries[1];
};
struct Hash
{
    Table *table;
    void FUN_009563F0(unsigned);
    void FUN_00958600(Input *, unsigned);
};

void __fastcall FUN_00951910(Source *);
// Inserts an entry into a hash table, relocating an existing entry when
// necessary.
// From src/ThirdParty_Scaleform/0x00958600_FUN_00958600.cpp
// FUNCTION: 0x00958600
void Hash::FUN_00958600(Input *input, volatile unsigned hash)
{
    Source temp;
    volatile unsigned unused = 0;
    if (!table)
        FUN_009563F0(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_009563F0(table->mask * 2 + 2);
    Table *current = *(Table *volatile *)&table;
    unsigned index = hash;
    index &= current->mask;
    ++current->count;
    Table *t = table;
    Object *entry = &t->entries[index];
    if (entry->next == 0xfffffffe)
    {
        temp.FUN_00952090(input);
        entry->FUN_00953840(&temp, -1);
        FUN_00951910(&temp);
        return;
    }
    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != 0xfffffffe);
    Object *freeEntry = &t->entries[freeIndex];
    unsigned home = entry->ref->hash & t->mask;
    if (home == index)
    {
        if (freeEntry)
            freeEntry->FUN_009537F0(entry);
        RefObj *ref = *input->ref;
        ++ref->count;
        RefObj *old = entry->ref;
        if (--old->count == 0)
            old->FUN_009802B0();
        entry->ref = ref;
        entry->value.Assign(*input->value);
        entry->next = freeIndex;
    }
    else
    {
        Object *prev = &t->entries[home];
        while (prev->next != index)
            prev = &t->entries[prev->next];
        if (freeEntry)
            freeEntry->FUN_009537F0(entry);
        prev->next = freeIndex;
        RefObj *ref = *input->ref;
        ++ref->count;
        RefObj *old = entry->ref;
        if (--old->count == 0)
            old->FUN_009802B0();
        entry->ref = ref;
        entry->value.Assign(*input->value);
        entry->next = -1;
    }
}

#include <windows.h>
#include "GFxLog.h"

struct StringData
{
    int unk0, unk4;
    LONG refs;
    char text[1];
};
struct StringHolder
{
    StringData *data;
    StringHolder(const char *);
    unsigned FUN_0090EEA0();
    bool FUN_0091F8C0(const char *);
};
struct Pair
{
    StringHolder *key;
    unsigned *value;
};
struct HashTable
{
    bool FUN_0096B3E0(StringHolder *, unsigned *);
    void FUN_0096C6E0(Pair *);
};
class GFxSpriteDef
{
  public:
    char pad0[0x14];
    HashTable table;
    char pad18[4];
    unsigned unk1C;
    char pad20[0x10];
    unsigned char unk30;
    void AddFrameName(const char *, GFxLog *);
};
// Adds a frame name and updates special frame flags.
// From src/ThirdParty_Scaleform/0x0096C980_FUN_0096C980.cpp
// FUNCTION: 0x0096C980
void GFxSpriteDef::AddFrameName(const char *name, GFxLog *log)
{
    const char *original = name;
    StringHolder holder(name);
    StringHolder *str = &holder;
    union {
        Pair pair;
        unsigned old;
    };
    old = 0;
    if (table.FUN_0096B3E0(str, &old) == 1 && log)
        log->LogError("AddFrameName(%d, '%s') -- frame name already assigned to "
                      "frame %d; overriding\n",
                      unk1C, original, old);
    if (str->FUN_0090EEA0() > 0 && str->data->text[0] == '_')
    {
        if (str->FUN_0091F8C0("_up"))
            unk30 |= 1;
        else if (str->FUN_0091F8C0("_down"))
            unk30 |= 2;
        else if (str->FUN_0091F8C0("_over"))
            unk30 |= 4;
    }
    log = (GFxLog *)unk1C;
    pair.key = str;
    pair.value = (unsigned *)&log;
    table.FUN_0096C6E0(&pair);
    StringData *data = str->data;
    if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
        GMemory::Free(data);
}

class GASMovieClipObject
{
  public:
    char pad0[16];
    void **unk10;
};
class GFxSprite
{
  public:
    GASMovieClipObject *FUN_0096CFA0();
    void *FUN_0097ED00(unsigned *);
    bool FUN_0096D5B0(int, unsigned *, int, int);
};
extern bool FUN_0097BA20(unsigned *, int);
__forceinline bool Resolve(GFxSprite *sprite, unsigned *b, int c)
{
    void *value = sprite->FUN_0097ED00(b);
    typedef bool(__thiscall * Method)(GFxSprite *, void *, int, int);
    return ((Method *)(*(void ***)sprite))[0x3c](sprite, value, c, 0);
}
// Resolves a property on the sprite before forwarding it to the movie clip.
// From src/ThirdParty_Scaleform/0x0096D5B0_FUN_0096D5B0.cpp
// FUNCTION: 0x0096D5B0
bool GFxSprite::FUN_0096D5B0(int a, unsigned *b, int c, int d)
{
    if (FUN_0097BA20(b, 0))
    {
        if (Resolve((GFxSprite *)((char *)this - 0x6c), b, c))
            return true;
    }
    GASMovieClipObject *&clip = *(GASMovieClipObject **)((char *)this + 0x144);
    if (!clip && !((GFxSprite *)((char *)this - 0x6c))->FUN_0096CFA0())
        return false;
    void *iface = &clip->unk10;
    typedef bool(__thiscall * Forward)(void *, int, unsigned *, int, int);
    return ((Forward *)clip->unk10)[12](iface, a, b, c, d);
}

struct GMatrix2D
{
    float m[6];
    void SetIdentity();
};
struct Rect
{
    float x1, y1, x2, y2;
    bool IsEmpty() const
    {
        return x2 == x1 && y2 == y1;
    }
    Rect()
    {
    }
    Rect(const Rect &r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2)
    {
    }
    Rect &operator=(const Rect &r)
    {
        x1 = r.x1;
        y1 = r.y1;
        x2 = r.x2;
        y2 = r.y2;
        return *this;
    }
};
class GFxButtonCharacter
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual Rect Bounds(const GMatrix2D &);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual Rect StateBounds(const GMatrix2D &, int);
    Rect FUN_00970F40();
};
// Returns the first nonempty state bounds, or the default bounds.
// From src/ThirdParty_Scaleform/0x00970F40_FUN_00970F40.cpp
// FUNCTION: 0x00970F40
Rect GFxButtonCharacter::FUN_00970F40()
{
    GMatrix2D m;
    m.SetIdentity();
    Rect r;
    r = StateBounds(m, 3);
    if (!r.IsEmpty())
        return r;
    r = StateBounds(m, 2);
    if (!r.IsEmpty())
        return r;
    r = StateBounds(m, 1);
    if (!r.IsEmpty())
        return r;
    r = StateBounds(m, 0);
    if (!r.IsEmpty())
        return r;
    return Bounds(m);
}
