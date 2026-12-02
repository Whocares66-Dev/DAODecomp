// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include <stddef.h>
#include <new>
extern void *FUN_0041E210(size_t);
struct FeslObject
{
    int unk00;
    FeslObject *unk04;
    void FUN_0042EFB0(int, void *);
    FeslObject(FeslObject *) throw();
};
extern int DAT_00AE1A8C, DAT_00AE4F50, DAT_00AE4C38, DAT_00AE4C90, DAT_00AE4CE8, DAT_00AE50B8, DAT_00AE5110,
    DAT_00AE4D98, DAT_00AE4D40, DAT_00AE5178, DAT_00AE51D0, DAT_00AE4DF0, DAT_00AE4E48, DAT_00AE4EA0, DAT_00AE4EF8,
    DAT_00AE4F58, DAT_00AE4FB0, DAT_00AE5008, DAT_00AE5060, DAT_00AE5280;
struct FeslEntry
{
    int *table;
    FeslObject *owner;
    int id, zero;
    int rest[300];
    FeslEntry(FeslObject *o, int *t) throw() : owner(o), id(-1), zero(0)
    {
        table = t;
    }
};
// Registers the available FESL objects with their owner.
// From src/ThirdParty_Fesl/0x00432E20_FUN_00432E20.cpp
// FUNCTION: 0x00432E20
void __fastcall FUN_00432E20(FeslObject *self)
{
    FeslObject *owner = self->unk04;
    FeslEntry *p;
    void *memory;
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4C38);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(0, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4C90);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(1, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4CE8);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(2, p);
    memory = FUN_0041E210(0x14);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE50B8);
        ((char *)p)[0x10] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(3, p);
    memory = FUN_0041E210(0x14);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5110);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(4, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4D98);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(6, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4D40);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(5, p);
    memory = FUN_0041E210(0x4C0);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5178);
        p->rest[0] = 2;
        ((char *)p)[0x14] = 0;
        ((char *)p)[0x94] = 0;
        ((char *)p)[0xB4] = 0;
        ((char *)p)[0x4B4] = 0;
        p->rest[(0x4B8 - 0x10) / sizeof(int)] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(7, p);
    memory = FUN_0041E210(0x4BC);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE51D0);
        p->rest[0] = 3;
        p->rest[1] = 2;
        ((char *)p)[0x18] = 0;
        ((char *)p)[0x98] = 0;
        ((char *)p)[0xB8] = 0;
        ((char *)p)[0x4B8] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(8, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4DF0);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(9, p);
    memory = FUN_0041E210(0x4CC);
    p = (FeslEntry *)memory;
    if (p)
        p = (FeslEntry *)new (memory) FeslObject(owner);
    else
        p = 0;
    owner->FUN_0042EFB0(10, p);
    memory = FUN_0041E210(0x20);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4E48);
        p->rest[0] = 0;
        p->rest[1] = 0;
        ((char *)p)[0x18] = 0;
        ((char *)p)[0x19] = 0;
        p->rest[3] = 0;
        ((char *)p)[0x1A] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(11, p);
    memory = FUN_0041E210(0x60);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4EA0);
        p->rest[0] = 0;
        p->rest[1] = 0;
        p->rest[2] = 0;
        p->rest[3] = 0;
        ((char *)p)[0x20] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(12, p);
    memory = FUN_0041E210(0x18);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4EF8);
        p->rest[0] = 0;
        p->rest[1] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(13, p);
    memory = FUN_0041E210(0x18);
    p = (FeslEntry *)memory;
    if (p)
    {
        p->owner = owner;
        p->id = -1;
        p->zero = 0;
        *(volatile int *)&p->rest[0] = (int)&DAT_00AE1A8C;
        p->table = &DAT_00AE4F58;
        p->rest[0] = (int)&DAT_00AE4F50;
        ((char *)p)[0x14] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(14, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE4FB0);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(15, p);
    memory = FUN_0041E210(0x10);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5008);
    }
    else
        p = 0;
    owner->FUN_0042EFB0(17, p);
    memory = FUN_0041E210(0x18);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5060);
        p->rest[0] = 0;
        ((char *)p)[0x14] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(16, p);
    memory = FUN_0041E210(0x28);
    p = (FeslEntry *)memory;
    if (p)
    {
        p = new (memory) FeslEntry(owner, &DAT_00AE5280);
        p->rest[0] = 0;
        p->rest[1] = 0;
        p->rest[2] = 0;
        p->rest[3] = 0;
        ((char *)p)[0x20] = 0;
        ((volatile char *)p)[0x24] = 0;
    }
    else
        p = 0;
    owner->FUN_0042EFB0(18, p);
}

#include "Fesl/FeslDate.h"
#include "dao_vc8_intrin.h"
#include <string.h>

// The four unnamed base/derived pairs have no RTTI names. Their deleting
// destructors identify each type by its vftable. Use those symbols as type
// tags so the compiler emits the vptr stores during normal destruction.
namespace
{
extern const int PTR_FUN_00AE1A0C;
extern const int PTR_FUN_00AE5564;
extern const int PTR_FUN_00AE1C00;
extern const int PTR_FUN_00AE1BA4;
extern const int PTR_FUN_00AE5664;
extern const int PTR_FUN_00AE5684;
extern const int PTR_FUN_00AE570C;
extern const int PTR_FUN_00AE5738;

template <const int &Table> struct ReceiverForVtable;

struct Links
{
    Links *next;
    Links *prev;
    __forceinline Links()
    {
        memset(this, 0, 8);
    }
};

template <class Value> struct FeslU12Node : Links
{
    Value value;
};

} // namespace

class FeslContext
{
  public:
    void FUN_0042E390(int object);
};

void __stdcall FUN_0041CEC0(void *p, int size);
void *__stdcall FUN_0041CE80(unsigned size, int unused);
#include <string.h>
namespace Physics
{
struct FeslU12MemoryReadStream
{
    void vfunction8(const void *) throw();
    __forceinline FeslU12MemoryReadStream()
    {
        vfunction8("EASTL list");
    }
    __forceinline FeslU12MemoryReadStream(const FeslU12MemoryReadStream &other)
    {
        vfunction8(&other);
    }
};
} // namespace Physics

namespace Fesl
{

class FeslU12FeslDateTime : public FeslDate
{
  public:
    __forceinline ~FeslU12FeslDateTime() throw()
    {
    }
    unsigned char unk8, unk9, unkA;
};
} // namespace Fesl

typedef FeslContext *(__thiscall *ContextGetter)(void *);
typedef void *(__thiscall *ServiceGetter)(void *);
extern void *volatile DAT_00C1D9E4;

namespace
{
__forceinline FeslContext *GetContext()
{
    void *manager = DAT_00C1D9E4;
    void *service = ((ServiceGetter *)*(void ***)manager)[24](manager);
    return service ? ((ContextGetter *)*(void ***)service)[0](service) : 0;
}

__forceinline void Deallocate(void *allocator, void *node, int size)
{
    // Each caller passes the list allocator in ECX. The matched free routine
    // consumes the two stack arguments and leaves the allocator unused.
    typedef void(__thiscall * Deallocator)(void *, void *, int);
    reinterpret_cast<Deallocator>(FUN_0041CEC0)(allocator, node, size);
}

// The containing constructor at 0x0043CDA0 names this allocator "EASTL list".
struct CopyTag
{
    unsigned char c;
    __forceinline CopyTag() : c(0)
    {
    }
};
template <class Value> struct List
{
    Links head;
    Physics::FeslU12MemoryReadStream allocator;

    void FUN_0043F110();
    void FUN_0043AB40(Links *, Links *, Links *, CopyTag) throw();
    void *FUN_0041CE80(unsigned, int) throw();
    __forceinline List()
    {
        head.next = &head;
        head.prev = &head;
    }
    __forceinline List(const List &other) throw() : allocator(other.allocator)
    {
        head.next = &head;
        head.prev = &head;
        FUN_0043AB40(&head, other.head.next, (Links *)&other.head, CopyTag());
    }

    __forceinline void destroyNodes() throw()
    {
        Links *it = head.next;
        while (it != &head)
        {
            FeslU12Node<Value> *node = static_cast<FeslU12Node<Value> *>(it);
            it = it->next;
            node->value.Value::~Value();
            Deallocate(&allocator, node, sizeof(*node));
        }
    }

    __forceinline ~List() throw()
    {
        destroyNodes();
    }
};

// The copy constructor at 0x00437920 copies both date-times and both strings.
typedef struct
{
    __int64 unk0;
    int unk8, unkC;
    Fesl::FeslU12FeslDateTime unk10;
    Fesl::FeslU12FeslDateTime unk1C;
    int unk28;
    char unk2C[32];
    char unk4C[32];
} LeafValue;

template <> struct ReceiverForVtable<PTR_FUN_00AE1A0C>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(int) = 0;
    virtual void vf0C(void *) = 0;
};

template <> struct ReceiverForVtable<PTR_FUN_00AE5564>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
    virtual const char *vf04() const = 0;
    virtual const char *vf08() const = 0;
    virtual bool vf0C(char *, char *, unsigned int) = 0;
    virtual const __int64 *vf10() const = 0;
    virtual bool vf14() = 0;
    virtual int vf18() = 0;
    virtual bool vf1C() = 0;
    virtual const Fesl::FeslU12FeslDateTime *vf20() = 0;
    virtual void vf24(int) = 0;
    virtual void *vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
};

template <> struct ReceiverForVtable<PTR_FUN_00AE1C00>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(const char *) = 0;
    virtual void *vf0C(int) = 0;
    virtual void vf10(void *) = 0;
};

template <> struct ReceiverForVtable<PTR_FUN_00AE1BA4>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
    virtual const char *vf04() const = 0;
    virtual int vf08() = 0;
    virtual void *vf0C() = 0;
    virtual bool vf10(char *, char *, unsigned int) = 0;
    virtual void vf14() = 0;
    virtual void vf18(int) = 0;
    virtual void vf1C() = 0;
};

template <> struct ReceiverForVtable<PTR_FUN_00AE5664> : ReceiverForVtable<PTR_FUN_00AE1A0C>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
    virtual int vf04();
    virtual void *vf08(int);
    virtual void vf0C(void *);
    List<LeafValue> unk4;
};

template <> struct ReceiverForVtable<PTR_FUN_00AE5684> : ReceiverForVtable<PTR_FUN_00AE5564>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
        _ReadWriteBarrier();
        if (GetContext())
            GetContext()->FUN_0042E390(reinterpret_cast<int>(this));
    }
    virtual const char *vf04() const;
    virtual const char *vf08() const;
    virtual bool vf0C(char *, char *, unsigned int);
    virtual const __int64 *vf10() const;
    virtual bool vf14();
    virtual int vf18();
    virtual bool vf1C();
    virtual const Fesl::FeslU12FeslDateTime *vf20();
    virtual void vf24(int);
    virtual void *vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    char unk4[32];
    char unk24[32];
    int unk44;
    __int64 unk48;
    int unk50, unk54;
    Fesl::FeslU12FeslDateTime unk58;
    ReceiverForVtable<PTR_FUN_00AE5664> unk64;
};

template <> struct ReceiverForVtable<PTR_FUN_00AE570C> : ReceiverForVtable<PTR_FUN_00AE1C00>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
    __forceinline ReceiverForVtable(const ReceiverForVtable &other) throw() : unk4(other.unk4)
    {
    }
    virtual int vf04();
    virtual void *vf08(const char *);
    virtual void *vf0C(int);
    virtual void vf10(void *);
    List<ReceiverForVtable<PTR_FUN_00AE5684> > unk4;
};

template <> struct ReceiverForVtable<PTR_FUN_00AE5738> : ReceiverForVtable<PTR_FUN_00AE1BA4>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
    virtual const char *vf04() const;
    virtual int vf08();
    virtual void *vf0C();
    virtual bool vf10(char *, char *, unsigned int);
    virtual void vf14();
    virtual void vf18(int);
    virtual void vf1C();
    struct Text32
    {
        int data[8];
    } unk4;
    ReceiverForVtable<PTR_FUN_00AE570C> unk24;
    ReceiverForVtable() throw();
    __forceinline ReceiverForVtable(const ReceiverForVtable &other) throw() : unk4(other.unk4), unk24(other.unk24)
    {
    }
};
} // namespace

struct FeslU12Record
{
    char pad[0x28];
    char name[32];
    char pad48[4];
    int state;
    char rest[0x14];
};
struct FeslU12Obj
{
    char pad[0x64];
    List<ReceiverForVtable<PTR_FUN_00AE5738> > list;
    char pad70[0x70];
    FeslU12Record *first;
    FeslU12Record *last;
    void FUN_0043FB30() throw();
};
// Rebuilds the achievement groups from the current records.
// From src/ThirdParty_Fesl/0x0043FB30_FUN_0043FB30.cpp
// FUNCTION: 0x0043FB30
void FeslU12Obj::FUN_0043FB30() throw()
{
    list.FUN_0043F110();
    Links *head = &list.head;
    head->next = head;
    head->prev = head;
    for (FeslU12Record *it = first; it != last; ++it)
    {
        if (it->state != 1)
        {
            ReceiverForVtable<PTR_FUN_00AE5738> value;
            if (it->name == 0)
                ((char *)&value.unk4)[0] = 0;
            else
                strncpy((char *)&value.unk4, it->name, 32);
            List<ReceiverForVtable<PTR_FUN_00AE5738> > *dest = &list;
            FeslU12Node<ReceiverForVtable<PTR_FUN_00AE5738> > *node =
                (FeslU12Node<ReceiverForVtable<PTR_FUN_00AE5738> >
                     *)((List<ReceiverForVtable<PTR_FUN_00AE5738> > *)((char *)dest + 8))
                    ->FUN_0041CE80(0x3c, 0);
            if (&node->value)
                node->value.ReceiverForVtable<PTR_FUN_00AE5738>::ReceiverForVtable(value);
            node->next = &dest->head;
            node->prev = dest->head.prev;
            dest->head.prev->next = node;
            dest->head.prev = node;
        }
    }
}

int DAT_00AE51D0 = 4401296;
int DAT_00AE4F58 = 4402336;
int DAT_00AE5008 = 4399808;
int DAT_00AE50B8 = 4402672;
int DAT_00AE4C38 = 4399808;
int DAT_00AE4F50 = 4399184;
int DAT_00AE4E48 = 4402000;
int DAT_00AE4D40 = 4399808;
int DAT_00AE4C90 = 4399808;
int DAT_00AE4EA0 = 4405168;
int DAT_00AE4EF8 = 4404368;
int DAT_00AE5110 = 4402672;
int DAT_00AE4D98 = 4399808;
int DAT_00AE5178 = 4401248;
int DAT_00AE4FB0 = 4399808;
int DAT_00AE4DF0 = 4399808;
int DAT_00AE5280 = 4402512;
int DAT_00AE5060 = 4402400;
int DAT_00AE4CE8 = 4399808;
