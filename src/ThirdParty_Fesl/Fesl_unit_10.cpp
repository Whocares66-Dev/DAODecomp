struct FeslObject
{
    virtual ~FeslObject() throw();
};
struct FeslList
{
    int unk0, unk4, unk8;
};
void __fastcall FUN_00420D60(FeslList *) throw();
struct Holder
{
    void *begin;
    void *end;
    int unk8, unkC;
    void *inlineBuf;
    void FUN_0042ED10() throw();
    __forceinline ~Holder() throw()
    {
        FUN_0042ED10();
    }
};
// The destructor at 0x0042EFF0 restores these three interface tables.
extern const int PTR_FUN_00AE1B54, PTR_FUN_00AE1C00, PTR_FUN_00AE1A8C;
template <const int &Table> struct Interface;

template <> struct Interface<PTR_FUN_00AE1B54>
{
    __forceinline Interface() throw()
    {
    }
    virtual ~Interface() throw()
    {
    }
    virtual void vf04(void *, void *, unsigned) = 0;
    virtual void vf08(void *, const void *, unsigned, int) = 0;
    virtual int vf0C(void *) = 0;
    virtual void vf10(void *, unsigned, unsigned, int) = 0;
    virtual int vf14(void *) = 0;
    virtual void vf18(const void *, const void *, unsigned) = 0;
    virtual void vf1C(const void *, unsigned, unsigned) = 0;
    virtual void vf20(unsigned) = 0;
};

template <> struct Interface<PTR_FUN_00AE1C00>
{
    __forceinline Interface() throw()
    {
    }
    virtual ~Interface() throw()
    {
    }
    virtual void vf04Connected() = 0;
    virtual void vf08Disconnected() = 0;
    virtual void connectionError(int) = 0;
    virtual void received(void *) = 0;
};

template <> struct Interface<PTR_FUN_00AE1A8C>
{
    __forceinline Interface() throw()
    {
    }
    virtual ~Interface() throw()
    {
    }
    virtual void idle(unsigned) = 0;
};

struct TransactorImpl : Interface<PTR_FUN_00AE1B54>, Interface<PTR_FUN_00AE1C00>, Interface<PTR_FUN_00AE1A8C>
{
    virtual ~TransactorImpl() throw();
    virtual void vf04(void *, void *, unsigned);
    virtual void vf08(void *, const void *, unsigned, int);
    virtual int vf0C(void *);
    virtual void vf10(void *, unsigned, unsigned, int);
    virtual int vf14(void *);
    virtual void vf18(const void *, const void *, unsigned);
    virtual void vf1C(const void *, unsigned, unsigned);
    virtual void vf20(unsigned);
    virtual void Nonblock(void *, const void *, const void *, unsigned, int);
    virtual void vf04Connected();
    virtual void vf08Disconnected();
    virtual void connectionError(int);
    virtual void received(void *);
    virtual void idle(unsigned);

    int padC[8];
    Holder array;
    int pad40[(0x33c0 - 0x40) / 4];
    FeslObject *object;
    FeslList list;
};
// Deletes the owned object, clears the list, and destroys the transaction
// array.
// From src/ThirdParty_Fesl/0x0042EFF0_FUN_0042EFF0.cpp
// FUNCTION: 0x0042EFF0
TransactorImpl::~TransactorImpl() throw()
{
    delete object;
    object = 0;
    FUN_00420D60(&list);
}

#include "Fesl/FeslDate.h"
#include "dao_vc8_intrin.h"

__forceinline Fesl::FeslDate::~FeslDate()
{
}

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
};

template <class Value> struct Node : Links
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

class FeslDateTime : public FeslDate
{
  public:
    __forceinline ~FeslDateTime() throw()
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
template <class Value> struct List
{
    Links head;
    int allocator;

    void FUN_0043F110();

    __forceinline void destroyNodes() throw()
    {
        Links *it = head.next;
        while (it != &head)
        {
            Node<Value> *node = static_cast<Node<Value> *>(it);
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
    Fesl::FeslDateTime unk10;
    Fesl::FeslDateTime unk1C;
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
    virtual const Fesl::FeslDateTime *vf20() = 0;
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
    virtual const Fesl::FeslDateTime *vf20();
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
    Fesl::FeslDateTime unk58;
    ReceiverForVtable<PTR_FUN_00AE5664> unk64;
};

template <> struct ReceiverForVtable<PTR_FUN_00AE570C> : ReceiverForVtable<PTR_FUN_00AE1C00>
{
    __forceinline virtual ~ReceiverForVtable() throw()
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
    char unk4[32];
    ReceiverForVtable<PTR_FUN_00AE570C> unk24;
};
} // namespace

// Frees the achievement group nodes after destroying their achievements and
// histories.
// From src/ThirdParty_Fesl/0x0043F110_FUN_0043F110.cpp
// FUNCTION: 0x0043F110
template <> void List<ReceiverForVtable<PTR_FUN_00AE5738> >::FUN_0043F110()
{
    destroyNodes();
}
