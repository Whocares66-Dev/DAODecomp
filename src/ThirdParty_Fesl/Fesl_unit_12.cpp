// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stddef.h>
#include <new>
extern void *FUN_0041E210(size_t);
extern int DAT_00AE1A8C, DAT_00AE4F50, DAT_00AE4C38, DAT_00AE4C90, DAT_00AE4CE8, DAT_00AE50B8, DAT_00AE5110,
    DAT_00AE4D98, DAT_00AE4D40, DAT_00AE5178, DAT_00AE51D0, DAT_00AE4DF0, DAT_00AE4E48, DAT_00AE4EA0, DAT_00AE4EF8,
    DAT_00AE4F58, DAT_00AE4FB0, DAT_00AE5008, DAT_00AE5060, DAT_00AE5280;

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
#include "ServiceHubImpl.h"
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

namespace
{
__forceinline FeslContext *GetContext()
{
    void *manager = *reinterpret_cast<void *volatile *>(&DAT_00C1D9E4);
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
