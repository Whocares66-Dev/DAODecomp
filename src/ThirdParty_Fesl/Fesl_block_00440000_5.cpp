#include <string.h>
#include <new>
#include <intrin.h>

int __fastcall FUN_00443630(void *, __int64, __int64);

namespace Fesl
{
struct FeslDateTime
{
    int data[3];
    FeslDateTime();
    FeslDateTime(const FeslDateTime &);
    FeslDateTime &operator=(const FeslDateTime &);
};
} // namespace Fesl
namespace Physics
{
struct Fesl4405MemoryReadStream
{
    int data[2];
    void vfunction8(const char *);
};
} // namespace Physics
struct Fesl4405Record
{
    char pad0[0x28];
    char text1[32];
    char pad48[4];
    char text2[32];
    int unk6C[2];
    int value;
    Fesl::FeslDateTime date;
    int unk84;
};
struct FeslAllocator
{
    int unused;
    void *FUN_0041CE80(unsigned, int);
};
namespace eastl
{
template <class T, class A> struct Fesl4405Vector
{
    T *first;
    T *last;
    T *end;
    A allocator;
    Fesl4405Vector &FUN_0043FD80(const Fesl4405Vector &);
};
} // namespace eastl
typedef eastl::Fesl4405Vector<Fesl4405Record, FeslAllocator> RecordVector;
struct RecordMap
{
    RecordVector records;
    char flag;
    __forceinline void operator=(const RecordMap &rhs)
    {
        records.FUN_0043FD80(rhs.records);
        flag = rhs.flag;
    }
};
struct Fesl4405Input
{
    char pad[0x3c];
    int value;
    RecordMap map;
};
struct Fesl4405Owner
{
    char data[0x3c];
    Fesl4405Owner *FUN_0043C190(const Fesl4405Input *);
};
struct FeslDerived
{
    Fesl4405Owner owner;
    int value;
    RecordMap map;
    FeslDerived();
    void FUN_0043CE70();
};
struct List
{
    List *next;
    List *prev;
    FeslAllocator allocator;
    void FUN_0043A8C0();
};
struct FeslLookup
{
    Fesl4405Input *FUN_00439C00(const char *);
};
struct Fesl4405Clock
{
    virtual void f00();
    virtual void f04();
    virtual __int64 f08();
};
struct Service
{
    virtual void f00();
    virtual void f04();
    virtual int f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual Fesl4405Clock *f28();
};
struct Manager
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
    virtual FeslLookup *f3c();
    virtual void f40();
    virtual void f44();
    virtual Service *f48();
};
extern Manager *DAT_00C1D9E4;
Service *FUN_0041E260();
void *__stdcall FUN_0041CE80(unsigned, int);
struct TimeValue
{
    __int64 value;
    int kind;
    int unkC;
    TimeValue() : value(0), kind(0)
    {
    }
    TimeValue(__int64 v) : value(v), kind(1)
    {
    }
};
struct RecordList
{
    RecordList *next;
    RecordList *prev;
    int allocator;
    RecordList()
    {
        memset(&next, 0, 2 * sizeof(RecordList *));
        ((Physics::Fesl4405MemoryReadStream *)&allocator)->vfunction8("EASTL list");
        next = this;
        prev = this;
    }
};
struct BaseC
{
    virtual ~BaseC() throw();
    RecordList list;
};
#pragma pack(push, 4)
struct Derived
{
    virtual ~Derived() throw();
    int text1[8];
    int text2[8];
    int value;
    TimeValue time;
    Fesl::FeslDateTime date;
    BaseC member;
    Derived()
    {
        ((char *)text1)[0] = 0;
        ((char *)text2)[0] = 0;
        value = 0;
    }
    Derived(const Derived &);
};
#pragma pack(pop)
struct Fesl4405Node
{
    Fesl4405Node *next;
    Fesl4405Node *prev;
    Derived data;
};
struct FeslObject
{
    char pad0[4];
    char key[32];
    char pad24[4];
    List list;
    void *FUN_00440B50();
};
// Copies records from the named lookup into the object's list.

namespace Fesl
{
struct FeslDate
{
    void FUN_004407C0();
};
} // namespace Fesl
struct FeslTail10
{
    void FUN_0043CE70();
};
struct FeslAlloc
{
    int value;
    void FUN_0041CEC0(void *, int);
};
struct Elem
{
    char *first;
    char *last;
    char *cap;
    FeslAlloc alloc;
    Fesl::FeslDate date;
    char pad[0x53];
};
struct Fesl4405State
{
    char pad[0xe0];
    Elem *first;
    Elem *last;
};
Elem *FUN_00440A60(Elem *, Elem *, Elem *);
void __stdcall FUN_0041CEC0(void *, int);
// Cleans the records and removes those without entries.

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct Out
{
    int f[7];
};
struct Src
{
    int pad[9];
    int unk24;
};
struct Fesl4405Sink
{
    virtual void v0();
    virtual void v1();
    virtual void v2(Src *, void *, int, int);
};
struct Mid
{
    virtual Fesl4405Sink *v0();
};
struct Top
{
    virtual void v0();
    virtual Mid *v1();
};
void FUN_00431FA0();
Top *FUN_0041E250();
struct Blob
{
    Out *FUN_00442CE0(int, int);
};
struct __multiple_inheritance Fesl_Holder;
struct Cb
{
    void (*fn)();
    Fesl_Holder *owner;
    void (Fesl_Holder::*fn2)();
    int *result;
    int unk2;
    Cb(Fesl_Holder *o, void (Fesl_Holder::*f)())
    {
        memset(&fn2, 0, 16);
        owner = o;
        fn = FUN_00431FA0;
        fn2 = f;
    }
};
struct Fesl_Holder
{
    int pad[64];
    Blob blob;
    void FUN_004438B0();
    void FUN_00443B80(Src *, const int *);
};
__forceinline int *Dispatch(Fesl4405Sink *s, Src *src, Fesl_Holder *owner, void (Fesl_Holder::*fn)())
{
    Cb cb(owner, fn);
    s->v2(src, &cb, 0, 10000);
    return cb.result;
}
// Submits a member callback and copies six caller-supplied words into a new
// record.

struct FeslSub
{
    void FUN_004433C0(int *);
};
struct FeslState
{
    int pad[2];
    FeslState *FUN_00443450();
    void FUN_00442970(int);
    void FUN_00443C30(int *);
};

// Copies the state at +0xE0 from the supplied object.

// From src/ThirdParty_Fesl/0x00440B50_FUN_00440B50.cpp
// FUNCTION: 0x00440B50
void *FeslObject::FUN_00440B50()
{
    List *head = &list;
    head->FUN_0043A8C0();
    head->next = head;
    head->prev = head;
    struct
    {
        int local[30];
        int storage[21];
    } frame;
    FeslDerived &result = *(FeslDerived *)frame.storage;
    result.FeslDerived::FeslDerived();
    FeslLookup *lookup = DAT_00C1D9E4->f3c();
    Fesl4405Input *input = lookup->FUN_00439C00(key);
    if (input)
    {
        result.owner.FUN_0043C190(input);
        result.value = input->value;
        result.map = input->map;
    }
    for (Fesl4405Record *p = result.map.records.first; p != result.map.records.last;)
    {
        Derived &d = *(Derived *)frame.local;
        d.Derived::Derived();
        if (!p->text1)
            ((char *)d.text1)[0] = 0;
        else
            strncpy((char *)d.text1, p->text1, 32);
        if (!p->text2)
            ((char *)d.text2)[0] = 0;
        else
            strncpy((char *)d.text2, p->text2, 32);
        d.value = p->value;
        if (FUN_0041E260() && (FUN_0041E260()->f08() == 5 || FUN_0041E260()->f08() == 4))
        {
            d.time = TimeValue(DAT_00C1D9E4->f48()->f28()->f08());
        }
        if (&p->date)
            d.date = p->date;
        Fesl4405Node *n = (Fesl4405Node *)head->allocator.FUN_0041CE80(0x80, 0);
        if (&n->data)
            n->data.Derived::Derived(d);
        n->next = (Fesl4405Node *)head;
        n->prev = (Fesl4405Node *)head->prev;
        head->prev->next = (List *)n;
        head->prev = (List *)n;
        ++p;
        d.Derived::~Derived();
    }
    result.FUN_0043CE70();
    return pad24;
}

// From src/ThirdParty_Fesl/0x00441010_FUN_00441010.cpp
// FUNCTION: 0x00441010
void __fastcall FUN_00441010(Fesl4405State *s)
{
    Elem *p = s->first;
    Elem *end = s->last;
    for (; p != end; ++p)
        p->date.FUN_004407C0();
    p = s->first;
    while (p != s->last)
    {
        Elem *next = p + 1;
        if ((*(char **)((char *)p + 0x54) - *(char **)((char *)p + 0x50)) / 0x88 == 0)
        {
            if (next < s->last)
                FUN_00440A60(next, s->last, p);
            --s->last;
            Elem *q = s->last;
            ((FeslTail10 *)((char *)q + 0x10))->FUN_0043CE70();
            int n = q->cap - q->first;
            if (n > 1 && q->first)
                q->alloc.FUN_0041CEC0(q->first, n);
        }
        else
            ++p;
    }
}

// From src/ThirdParty_Fesl/0x00443B80_FUN_00443B80.cpp
// FUNCTION: 0x00443B80
void Fesl_Holder::FUN_00443B80(Src *src, const int *values)
{
    Out *out = blob.FUN_00442CE0(-1, 0);
    Dispatch(FUN_0041E250()->v1()->v0(), src, this, &Fesl_Holder::FUN_004438B0);
    out->f[6] = src->unk24;
    const int *p = values;
    out->f[0] = p[0];
    out->f[1] = p[1];
    out->f[2] = p[2];
    out->f[3] = p[3];
    out->f[4] = p[4];
    out->f[5] = p[5];
}

// From src/ThirdParty_Fesl/0x00443C30_FUN_00443C30.cpp
// FUNCTION: 0x00443C30
void FeslState::FUN_00443C30(int *value)
{
    FeslState *state = (FeslState *)((char *)this + 8);
    if (state)
    {
        state->FUN_00443450();
    }
    if (value)
    {
        state->FUN_00442970((int)value);
        ((FeslSub *)((char *)state + 0xe0))->FUN_004433C0(value + 0x38);
    }
}
