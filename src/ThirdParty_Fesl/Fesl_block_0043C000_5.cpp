// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
namespace Physics
{
struct MemoryReadStream
{
    void vfunction8(const char *data);
};
} // namespace Physics

namespace Fesl
{
struct FeslDateTime
{
    int data[3];
    FeslDateTime(const FeslDateTime &other);
};
} // namespace Fesl

struct FeslBuffer
{
    char *begin;
    char *current;
    char *end;
    void FUN_00433270(const char *first, const char *last);
};

struct FUN_0043CB30_Obj : FeslBuffer
{
    Physics::MemoryReadStream stream;
    Fesl::FeslDateTime dateTime;
    FUN_0043CB30_Obj *FUN_0043CB30(const FUN_0043CB30_Obj &other);
};

#include <intrin.h>
#include <string.h>
#include <Fesl/FeslDate.h>

struct FeslAllocCopy
{
    void FUN_0041CE70(const void *);
};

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

template <const int &Table> struct FeslReceiverForVtable;

struct FeslLinks
{
    FeslLinks *next;
    FeslLinks *prev;
};

template <class Value> struct FeslNode : FeslLinks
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

namespace Fesl
{
__forceinline FeslDate::~FeslDate()
{
}
} // namespace Fesl
namespace
{
class FeslDateTimeVal : public Fesl::FeslDate
{
  public:
    __forceinline ~FeslDateTimeVal()
    {
    }
    unsigned char unk8, unk9, unkA;
};
} // namespace

typedef FeslContext *(__thiscall *FeslContextGetter)(void *);
typedef void *(__thiscall *FeslServiceGetter)(void *);
extern void *volatile DAT_00C1D9E4;

namespace
{
__forceinline FeslContext *GetContext()
{
    void *manager = DAT_00C1D9E4;
    void *service = ((FeslServiceGetter *)*(void ***)manager)[24](manager);
    return service ? ((FeslContextGetter *)*(void ***)service)[0](service) : 0;
}

__forceinline void Deallocate(void *allocator, void *node, int size)
{
    typedef void(__thiscall * Deallocator)(void *, void *, int);
    reinterpret_cast<Deallocator>(FUN_0041CEC0)(allocator, node, size);
}

union FeslTypeWord {
    int word;
    unsigned char tag;
    __forceinline FeslTypeWord() : tag(0)
    {
    }
};

struct FeslListBase
{
    FeslLinks head;
    int allocator;
    __forceinline FeslListBase(const int &alloc) : head()
    {
        ((FeslAllocCopy *)&allocator)->FUN_0041CE70(&alloc);
        head.next = &head;
        head.prev = &head;
    }
};

struct FeslConstIter
{
    FeslLinks *node;
    __forceinline FeslConstIter(FeslLinks *p) : node(p)
    {
    }
};

template <class Value> struct FeslList : FeslListBase
{
    void FUN_0043AB40(FeslLinks *, FeslConstIter, FeslConstIter, FeslTypeWord);
    FeslList &FUN_0043C030(const FeslList *);
    __forceinline FeslList(const FeslList &rhs) : FeslListBase(rhs.allocator)
    {
        FUN_0043AB40(&head, FeslConstIter(rhs.head.next), FeslConstIter((FeslLinks *)&rhs.head), FeslTypeWord());
    }
    void FUN_0043F110();

    __forceinline void destroyNodes()
    {
        FeslLinks *it = head.next;
        while (it != &head)
        {
            FeslNode<Value> *node = static_cast<FeslNode<Value> *>(it);
            it = it->next;
            node->value.Value::~Value();
            Deallocate(&allocator, node, sizeof(*node));
        }
    }

    __forceinline ~FeslList()
    {
        destroyNodes();
    }
};

typedef struct
{
    __int64 unk0;
    int unk8, unkC;
    FeslDateTimeVal unk10;
    FeslDateTimeVal unk1C;
    int unk28;
    char unk2C[32];
    char unk4C[32];
} FeslLeafValue;

template <> struct FeslReceiverForVtable<PTR_FUN_00AE1A0C>
{
    __forceinline virtual ~FeslReceiverForVtable()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(int) = 0;
    virtual void vf0C(void *) = 0;
};

template <> struct FeslReceiverForVtable<PTR_FUN_00AE5564>
{
    __forceinline virtual ~FeslReceiverForVtable()
    {
    }
    virtual const char *vf04() const = 0;
    virtual const char *vf08() const = 0;
    virtual bool vf0C(char *, char *, unsigned int) = 0;
    virtual const __int64 *vf10() const = 0;
    virtual bool vf14() = 0;
    virtual int vf18() = 0;
    virtual bool vf1C() = 0;
    virtual const FeslDateTimeVal *vf20() = 0;
    virtual void vf24(int) = 0;
    virtual void *vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
};

template <> struct FeslReceiverForVtable<PTR_FUN_00AE1C00>
{
    __forceinline virtual ~FeslReceiverForVtable()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(const char *) = 0;
    virtual void *vf0C(int) = 0;
    virtual void vf10(void *) = 0;
};

template <> struct FeslReceiverForVtable<PTR_FUN_00AE1BA4>
{
    __forceinline virtual ~FeslReceiverForVtable()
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

template <> struct FeslReceiverForVtable<PTR_FUN_00AE5664> : FeslReceiverForVtable<PTR_FUN_00AE1A0C>
{
    __forceinline virtual ~FeslReceiverForVtable()
    {
    }
    virtual int vf04();
    virtual void *vf08(int);
    virtual void vf0C(void *);
    FeslList<FeslLeafValue> unk4;
};

template <> struct FeslReceiverForVtable<PTR_FUN_00AE5684> : FeslReceiverForVtable<PTR_FUN_00AE5564>
{
    __forceinline virtual ~FeslReceiverForVtable()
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
    virtual const FeslDateTimeVal *vf20();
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
    FeslDateTimeVal unk58;
    FeslReceiverForVtable<PTR_FUN_00AE5664> unk64;
};

template <> struct FeslReceiverForVtable<PTR_FUN_00AE570C> : FeslReceiverForVtable<PTR_FUN_00AE1C00>
{
    __forceinline FeslReceiverForVtable(const FeslReceiverForVtable &rhs) : unk4(rhs.unk4)
    {
    }
    __forceinline virtual ~FeslReceiverForVtable()
    {
    }
    virtual int vf04();
    virtual void *vf08(const char *);
    virtual void *vf0C(int);
    virtual void vf10(void *);
    FeslList<FeslReceiverForVtable<PTR_FUN_00AE5684> > unk4;
};

template <> struct FeslReceiverForVtable<PTR_FUN_00AE5738> : FeslReceiverForVtable<PTR_FUN_00AE1BA4>
{
    __forceinline FeslReceiverForVtable(const FeslReceiverForVtable &rhs) : unk4(rhs.unk4), unk24(rhs.unk24)
    {
    }
    __forceinline FeslReceiverForVtable &operator=(const FeslReceiverForVtable &rhs)
    {
        for (int i = 0; i < 32; ++i)
            ((char *)&unk4)[i] = ((const char *)&rhs.unk4)[i];
        unk24.unk4.FUN_0043C030(&rhs.unk24.unk4);
        return *this;
    }
    __forceinline virtual ~FeslReceiverForVtable()
    {
    }
    virtual const char *vf04() const;
    virtual int vf08();
    virtual void *vf0C();
    virtual bool vf10(char *, char *, unsigned int);
    virtual void vf14();
    virtual void vf18(int);
    virtual void vf1C();
    struct Bytes
    {
        int words[8];
    } unk4;
    FeslReceiverForVtable<PTR_FUN_00AE570C> unk24;
};
} // namespace

namespace
{
typedef FeslReceiverForVtable<PTR_FUN_00AE5738> FeslValue;
}
extern "C" typedef bool FeslCompare(FeslValue, FeslValue);
struct FeslIterator
{
    FeslLinks *node;
    __forceinline FeslIterator(const FeslIterator &other) : node(other.node)
    {
    }
    __forceinline FeslIterator(FeslLinks *p) : node(p)
    {
    }
    __forceinline bool operator!=(const FeslIterator &other) const
    {
        return node != other.node;
    }
    __forceinline FeslIterator &operator++()
    {
        node = node->next;
        return *this;
    }
    __forceinline FeslIterator &operator--()
    {
        node = node->prev;
        return *this;
    }
    __forceinline FeslValue &operator*() const
    {
        return static_cast<FeslNode<FeslValue> *>(node)->value;
    }
};

// From src/ThirdParty_Fesl/0x0043CB30_FUN_0043CB30.cpp
// Initializes a buffer, stream and date-time from another FESL record.
// FUNCTION: 0x0043CB30
FUN_0043CB30_Obj *FUN_0043CB30_Obj::FUN_0043CB30(const FUN_0043CB30_Obj &other)
{
    begin = 0;
    current = 0;
    end = 0;
    stream.vfunction8((const char *)&other.stream);
    FUN_00433270(other.begin, other.current);
    dateTime.FeslDateTime::FeslDateTime(other.dateTime);
    return this;
}

// From src/ThirdParty_Fesl/0x0043EE20_FUN_0043EE20.cpp
// Insertion sorts linked records, copying each value and its nested list.
// FUNCTION: 0x0043EE20
void __cdecl FUN_0043EE20(FeslIterator first, FeslIterator last, FeslCompare *compare)
{
    if (first != last)
    {
        FeslIterator p = first;
        for (++p; p != last; ++p)
        {
            FeslValue value(*p);
            FeslIterator q = p;
            FeslIterator prev = p;
            --prev;
            while (q != first && compare(value, *prev))
            {
                *q = *prev;
                --q;
                --prev;
            }
            *q = value;
        }
    }
}
