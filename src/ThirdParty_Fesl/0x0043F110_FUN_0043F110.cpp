#include <intrin.h>

// The four unnamed base/derived pairs have no RTTI names. Their deleting
// destructors identify each type by its vftable. Use those symbols as type
// tags so the compiler emits the vptr stores during normal destruction.
namespace {
extern const int PTR_FUN_00AE1A0C;
extern const int PTR_FUN_00AE5564;
extern const int PTR_FUN_00AE1C00;
extern const int PTR_FUN_00AE1BA4;
extern const int PTR_FUN_00AE5664;
extern const int PTR_FUN_00AE5684;
extern const int PTR_FUN_00AE570C;
extern const int PTR_FUN_00AE5738;

template<const int& Table> struct ReceiverForVtable;

struct Links {
    Links* next;
    Links* prev;
};

template<class Value> struct Node : Links {
    Value value;
};

}

class FeslContext {
public:
    void FUN_0042E390(int object);
};

void __stdcall FUN_0041CEC0(void* p, int size);

namespace Fesl {
class FeslDate {
public:
    __forceinline virtual ~FeslDate() throw() {}
    virtual int vf04(const char* text);
    virtual void vf08();
    virtual void vf0C(char* buffer, unsigned int size);
    virtual bool vf10(const FeslDate& other) const;
    virtual bool vf14(const FeslDate& other) const;
    virtual bool vf18(const FeslDate& other) const;
    unsigned char unk4, unk5;
    unsigned short unk6;
};

class FeslDateTime : public FeslDate {
public:
    __forceinline ~FeslDateTime() throw() {}
    unsigned char unk8, unk9, unkA;
};
}

typedef FeslContext* (__thiscall *ContextGetter)(void*);
typedef void* (__thiscall *ServiceGetter)(void*);
extern void* volatile DAT_00C1D9E4;

namespace {
__forceinline FeslContext* GetContext()
{
    void* manager = DAT_00C1D9E4;
    void* service = ((ServiceGetter*)*(void***)manager)[24](manager);
    return service ? ((ContextGetter*)*(void***)service)[0](service) : 0;
}

__forceinline void Deallocate(void* allocator, void* node, int size)
{
    // Each caller passes the list allocator in ECX. The matched free routine
    // consumes the two stack arguments and leaves the allocator unused.
    typedef void (__thiscall *Deallocator)(void*, void*, int);
    reinterpret_cast<Deallocator>(FUN_0041CEC0)(allocator, node, size);
}

// The containing constructor at 0x0043CDA0 names this allocator "EASTL list".
template<class Value> struct List {
    Links head;
    int allocator;

    void FUN_0043F110();

    __forceinline void destroyNodes() throw()
    {
        Links* it = head.next;
        while (it != &head) {
            Node<Value>* node = static_cast<Node<Value>*>(it);
            it = it->next;
            node->value.Value::~Value();
            Deallocate(&allocator, node, sizeof(*node));
        }
    }

    __forceinline ~List() throw() { destroyNodes(); }
};

// The copy constructor at 0x00437920 copies both date-times and both strings.
typedef struct {
    __int64 unk0;
    int unk8, unkC;
    Fesl::FeslDateTime unk10;
    Fesl::FeslDateTime unk1C;
    int unk28;
    char unk2C[32];
    char unk4C[32];
} LeafValue;

template<> struct ReceiverForVtable<PTR_FUN_00AE1A0C> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual int vf04() = 0;
    virtual void* vf08(int) = 0;
    virtual void vf0C(void*) = 0;
};

template<> struct ReceiverForVtable<PTR_FUN_00AE5564> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual const char* vf04() const = 0;
    virtual const char* vf08() const = 0;
    virtual bool vf0C(char*, char*, unsigned int) = 0;
    virtual const __int64* vf10() const = 0;
    virtual bool vf14() = 0;
    virtual int vf18() = 0;
    virtual bool vf1C() = 0;
    virtual const Fesl::FeslDateTime* vf20() = 0;
    virtual void vf24(int) = 0;
    virtual void* vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
};

template<> struct ReceiverForVtable<PTR_FUN_00AE1C00> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual int vf04() = 0;
    virtual void* vf08(const char*) = 0;
    virtual void* vf0C(int) = 0;
    virtual void vf10(void*) = 0;
};

template<> struct ReceiverForVtable<PTR_FUN_00AE1BA4> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual const char* vf04() const = 0;
    virtual int vf08() = 0;
    virtual void* vf0C() = 0;
    virtual bool vf10(char*, char*, unsigned int) = 0;
    virtual void vf14() = 0;
    virtual void vf18(int) = 0;
    virtual void vf1C() = 0;
};

template<> struct ReceiverForVtable<PTR_FUN_00AE5664> : ReceiverForVtable<PTR_FUN_00AE1A0C> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual int vf04();
    virtual void* vf08(int);
    virtual void vf0C(void*);
    List<LeafValue> unk4;
};

template<> struct ReceiverForVtable<PTR_FUN_00AE5684> : ReceiverForVtable<PTR_FUN_00AE5564> {
    __forceinline virtual ~ReceiverForVtable() throw()
    {
        _ReadWriteBarrier();
        if (GetContext())
            GetContext()->FUN_0042E390(reinterpret_cast<int>(this));
    }
    virtual const char* vf04() const;
    virtual const char* vf08() const;
    virtual bool vf0C(char*, char*, unsigned int);
    virtual const __int64* vf10() const;
    virtual bool vf14();
    virtual int vf18();
    virtual bool vf1C();
    virtual const Fesl::FeslDateTime* vf20();
    virtual void vf24(int);
    virtual void* vf28();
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

template<> struct ReceiverForVtable<PTR_FUN_00AE570C> : ReceiverForVtable<PTR_FUN_00AE1C00> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual int vf04();
    virtual void* vf08(const char*);
    virtual void* vf0C(int);
    virtual void vf10(void*);
    List<ReceiverForVtable<PTR_FUN_00AE5684> > unk4;
};

template<> struct ReceiverForVtable<PTR_FUN_00AE5738> : ReceiverForVtable<PTR_FUN_00AE1BA4> {
    __forceinline virtual ~ReceiverForVtable() throw() {}
    virtual const char* vf04() const;
    virtual int vf08();
    virtual void* vf0C();
    virtual bool vf10(char*, char*, unsigned int);
    virtual void vf14();
    virtual void vf18(int);
    virtual void vf1C();
    char unk4[32];
    ReceiverForVtable<PTR_FUN_00AE570C> unk24;
};
}

// Frees the achievement group nodes after destroying their achievements and histories.
// FUNCTION: 0x0043F110
template<> void List<ReceiverForVtable<PTR_FUN_00AE5738> >::FUN_0043F110()
{
    destroyNodes();
}
