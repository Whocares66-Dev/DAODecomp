// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include <intrin.h>

void __stdcall FUN_0041CEC0(void *, int);
// The allocator call sites supply their context in ecx; the shared stdcall
// deallocator ignores it. Keep the actual free-function declaration and adapt
// its call ABI explicitly.
namespace Physics
{
struct Fesl43C2MemoryReadStream
{
    Fesl43C2MemoryReadStream *vfunction8(const void *);
    __forceinline void Release(void *p, int n)
    {
        typedef void(__thiscall * Deallocate)(Fesl43C2MemoryReadStream *, void *, int);
        ((Deallocate)&FUN_0041CEC0)(this, p, n);
    }
};
} // namespace Physics
struct FeslBuffer
{
    char *begin, *current, *end;
    Physics::Fesl43C2MemoryReadStream alloc;
    void FUN_00433270(const char *, const char *);
};
struct Range;
struct Fesl43C2Obj
{
    FeslBuffer a, b;
    Fesl43C2Obj *FUN_00438D90(int *, int *);
};
struct Fesl43C2Pair
{
    void *first;
    bool second;
};
struct Fesl43C2ObjA
{
    Fesl43C2Pair FUN_0043BFD0(const Range *);
};
struct Fesl43C2ObjB
{
    int unk0;
    Fesl43C2ObjA tree;
    void FUN_0043C1F0(const char *, const char *);
};
__forceinline void cleanup(FeslBuffer &f)
{
    int n = f.end - f.begin;
    if (n > 1 && f.begin)
        f.alloc.Release(f.begin, n);
}
// Builds a pair of strings and inserts it into the collection.

extern int DAT_00AE5708;
extern int DAT_00AE8840;
extern int DAT_00AE8988;
namespace Fesl
{
class Fesl43C2FeslDateTime
{
  public:
    void FUN_0043C100(const Fesl43C2FeslDateTime &);
    Fesl43C2FeslDateTime *FUN_0043C3A0(const Fesl43C2FeslDateTime &);
    int *unk0;
    int pad4[14];
    char unk3C[32];
    int unk5C, unk60, unk64;
    int *unk68;
    unsigned char unk6C, unk6D;
    unsigned short unk6E;
    unsigned char unk70, unk71, unk72, unk73, unk74;
};
} // namespace Fesl
// Copies the object and its embedded date and time.

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct List
{
    List *next;
    List *prev;
    void FUN_0043A8C0();
};
struct Fesl43C2Type
{
    int data[16];
    Fesl43C2Type();
};
struct Fesl43C2Class
{
    void Init();
};
struct FeslFields;
struct Fesl43C2OnlineFeatures;
typedef void (Fesl43C2OnlineFeatures::*MemberCallback)(void *, int);
struct Fesl43C2ClassA
{
    void FUN_00433700(FeslFields *, Fesl43C2OnlineFeatures *, MemberCallback, int, int);
};
struct Service
{
    virtual Fesl43C2ClassA *request();
    virtual void unk4();
    virtual void unk8();
    virtual void build(Fesl43C2Type *, int, int, int, int, int);
};
struct Errors;
struct Manager
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual Errors *errors();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual Service *service();
};
struct Fesl43C2State
{
    virtual void v0();
    virtual void v4();
    virtual int status();
};
extern Fesl43C2State *FUN_0041E260();
extern Manager *DAT_00C1D9E4;
typedef void(__thiscall *Callback)(void *, int);
struct Errors
{
    int FUN_00437650(int);
};
struct Callbacks
{
    void FUN_00438090(Callback, int);
};
extern void FUN_00431FE0();
struct Fesl43C2OnlineFeatures
{
    char pad0[0x84];
    List list;
    char pad8c[0x14];
    Callbacks callbacks;
    void FUN_0043BBD0(void *, int);
    void FUN_0043C840(int, int, int, int);
};
// Clears the pending list and dispatches an online request or an error
// callback.

#pragma intrinsic(_ReadWriteBarrier)
extern int DAT_00AE5758, DAT_00AE56F8;
namespace Fesl
{
struct FeslDate
{
    void FeslDate_Constructor_or_Destructor(void *, void *);
};
} // namespace Fesl
void __stdcall FUN_0041CEC0(void *, int);
struct Elem88
{
    char data[0x88];
};
struct Elem20
{
    char data[0x20];
};
template <class T> struct Vec
{
    T *first;
    T *last;
    T *end;
    int alloc;
    void FUN_00438ED0(T *, T *);
};
struct FeslTail10
{
    int vtable;
    Vec<Elem20> a;
    char pad[0x2c];
    Vec<Elem88> b;
    void FUN_0043CE70();
};
__forceinline void clear88(Vec<Elem88> *v)
{
    ((Fesl::FeslDate *)v)->FeslDate_Constructor_or_Destructor(v->first, v->last);
    if (v->first)
        ((void(__thiscall *)(int *, void *, int))FUN_0041CEC0)(&v->alloc, v->first, (v->end - v->first) * 0x88);
}
__forceinline void clear20(Vec<Elem20> *v)
{
    v->FUN_00438ED0(v->first, v->last);
    if (v->first)
        ((void(__thiscall *)(int *, void *, int))FUN_0041CEC0)(&v->alloc, v->first, (v->end - v->first) * 0x20);
}
// Releases the two embedded collections and resets their vtables.

struct FeslObject
{
    virtual void slot0();
    virtual int count();
    virtual int lookup(const char *);
};
struct FeslContext
{
    char pad[0x60];
    FeslObject object;
    void FUN_0043FB30();
    int FUN_0043FD30(const char *);
};
// Looks up a nonempty string, initializing the object if needed.

struct FeslRecord
{
    int data[34];
};

struct FeslAllocator
{
    void FUN_0041CEC0(void *storage, int bytes);
};

FeslRecord *FUN_0043CBE0(FeslRecord *first, FeslRecord *last, FeslRecord *dest);
FeslRecord **FUN_0043CB70(FeslRecord **out, FeslRecord *first, FeslRecord *last, FeslRecord *dest, FeslRecord *tag);

namespace eastl
{
template <class T, class Allocator> struct Fesl43C2Vector
{
    T *first;
    T *last;
    T *capacityEnd;
    Allocator allocator;

    T *FUN_0043F290(unsigned count, T *first, T *last);
    void FUN_0043B2C0(T *first, T *last);
    Fesl43C2Vector &FUN_0043FD80(const Fesl43C2Vector &other);
};
} // namespace eastl

typedef eastl::Fesl43C2Vector<FeslRecord, FeslAllocator> RecordVector;

// Copy-assigns the records, reusing the existing allocation when they fit.

// Scalar deleting destructor of Fesl43C2Fesl43C2Fesl (vftable 0x00AE5720, base
// 0x00AE1C00).

struct Fesl43C2FeslList
{
    void FUN_0043A900();
    __forceinline ~Fesl43C2FeslList()
    {
        FUN_0043A900();
    }
    int unk0;
    int unk4;
    int unk8;
};

struct Fesl43C2FeslListInterface
{
    virtual ~Fesl43C2FeslListInterface()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(const char *) = 0;
    virtual void *vf0C(int) = 0;
    virtual void vf10(void *) = 0;
};

struct Fesl43C2Fesl43C2Fesl : Fesl43C2FeslListInterface
{
    Fesl43C2Fesl43C2Fesl()
    {
    }
    virtual ~Fesl43C2Fesl43C2Fesl()
    {
    }
    virtual int vf04();
    virtual void *vf08(const char *);
    virtual void *vf0C(int);
    virtual void vf10(void *);
    Fesl43C2FeslList list;
};

// From src/ThirdParty_Fesl/0x0043C0D0_FUN_0043C0D0.cpp
// Destroys the owned list via FUN_0043A900, restores base vftable 0x00AE1C00,
// and frees if bit 0 is set.
// FUNCTION: 0x0043C0D0 Fesl43C2Fesl43C2Fesl::`scalar deleting destructor'
Fesl43C2Fesl43C2Fesl *Emit_0043C0D0()
{
    return new Fesl43C2Fesl43C2Fesl;
}

// From src/ThirdParty_Fesl/0x0043C1F0_FUN_0043C1F0.cpp
// FUNCTION: 0x0043C1F0
void Fesl43C2ObjB::FUN_0043C1F0(const char *a, const char *b)
{
    Physics::Fesl43C2MemoryReadStream x;
    Physics::Fesl43C2MemoryReadStream *xp = x.vfunction8("EASTL basic_string");
    FeslBuffer first;
    first.begin = 0;
    first.current = 0;
    first.end = 0;
    first.alloc.vfunction8(xp);
    first.FUN_00433270(a, a + strlen(a));
    Physics::Fesl43C2MemoryReadStream *yp = ((Physics::Fesl43C2MemoryReadStream *)&a)->vfunction8("EASTL basic_string");
    FeslBuffer second;
    second.begin = 0;
    second.current = 0;
    second.end = 0;
    second.alloc.vfunction8(yp);
    second.FUN_00433270(b, b + strlen(b));
    Fesl43C2Obj pair;
    tree.FUN_0043BFD0((Range *)pair.FUN_00438D90((int *)&first, (int *)&second));
    cleanup(pair.b);
    cleanup(pair.a);
    cleanup(second);
    cleanup(first);
}

// From src/ThirdParty_Fesl/0x0043C3A0_FUN_0043C3A0.cpp
// FUNCTION: 0x0043C3A0
Fesl::Fesl43C2FeslDateTime *Fesl::Fesl43C2FeslDateTime::FUN_0043C3A0(const Fesl43C2FeslDateTime &other)
{
    FUN_0043C100(other);
    unk0 = &DAT_00AE5708;
    unk5C = other.unk5C;
    unk60 = other.unk60;
    unk64 = other.unk64;
    unk68 = &DAT_00AE8840;
    unk6C = other.unk6C;
    unk6D = other.unk6D;
    unk6E = other.unk6E;
    unk68 = &DAT_00AE8988;
    unk70 = other.unk70;
    unk71 = other.unk71;
    unk72 = other.unk72;
    unk74 = other.unk74;
    strcpy(unk3C, other.unk3C);
    return this;
}

// From src/ThirdParty_Fesl/0x0043C840_FUN_0043C840.cpp
// FUNCTION: 0x0043C840
void Fesl43C2OnlineFeatures::FUN_0043C840(int a, int b, int c, int d)
{
    List *p = &list;
    p->FUN_0043A8C0();
    p->next = p;
    p->prev = p;
    bool ready = false;
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->status() == 5)
            ready = true;
        else if (FUN_0041E260()->status() == 4)
            ready = true;
    }
    if (!ready)
    {
        Errors *errors = DAT_00C1D9E4->errors();
        int e = errors->FUN_00437650(-0x2c3);
        callbacks.FUN_00438090((Callback)FUN_00431FE0, e);
        return;
    }
    {
        Fesl43C2Type fields;
        DAT_00C1D9E4->service()->build(&fields, a, b, c, d, 0);
        DAT_00C1D9E4->service()->request()->FUN_00433700((FeslFields *)&fields, this,
                                                         &Fesl43C2OnlineFeatures::FUN_0043BBD0, 0, 10000);
        ((Fesl43C2Class *)&fields)->Init();
    }
}

// From src/ThirdParty_Fesl/0x0043CE70_FUN_0043CE70.cpp
// FUNCTION: 0x0043CE70
void FeslTail10::FUN_0043CE70()
{
    Vec<Elem88> *x = &b;
    _ReadWriteBarrier();
    vtable = (int)&DAT_00AE5758;
    _ReadWriteBarrier();
    clear88(x);
    Vec<Elem20> *y = &a;
    _ReadWriteBarrier();
    vtable = (int)&DAT_00AE56F8;
    _ReadWriteBarrier();
    clear20(y);
}

// From src/ThirdParty_Fesl/0x0043FD30_FUN_0043FD30.cpp
// FUNCTION: 0x0043FD30
int FeslContext::FUN_0043FD30(const char *s)
{
    if (s && *s)
    {
        if (object.count() <= 0)
            FUN_0043FB30();
        return object.lookup(s);
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x0043FD80_FUN_0043FD80.cpp
// FUNCTION: 0x0043FD80
template <> RecordVector &RecordVector::FUN_0043FD80(const RecordVector &other)
{
    if (&other != this)
    {
        unsigned count = other.last - other.first;
        if (count > static_cast<unsigned>(capacityEnd - first))
        {
            FeslRecord *storage = FUN_0043F290(count, other.first, other.last);
            FUN_0043B2C0(first, last);
            if (first)
            {
                allocator.FUN_0041CEC0(first, (capacityEnd - first) * sizeof(FeslRecord));
            }
            first = storage;
            capacityEnd = storage + count;
        }
        else if (count > static_cast<unsigned>(last - first))
        {
            FUN_0043CBE0(other.first, other.first + (last - first), first);
            FeslRecord *dest = last;
            FeslRecord *volatile sourceEnd = other.last;
            FeslRecord *remainder = other.first + (dest - first);
            FUN_0043CB70(const_cast<FeslRecord **>(&sourceEnd), remainder, sourceEnd, dest, sourceEnd);
        }
        else
        {
            FeslRecord *newEnd = FUN_0043CBE0(other.first, other.last, first);
            FUN_0043B2C0(newEnd, last);
        }
        last = first + count;
    }
    return *this;
}
