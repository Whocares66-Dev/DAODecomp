// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include <intrin.h>
#include <string.h>
#include <new>

void __stdcall FUN_00437C20(int);

extern int DAT_00AE1A8C, DAT_00AE199C, DAT_00AE57B0, DAT_00AE57A8, DAT_00AE5774, DAT_00AE570C, DAT_00AE5760,
    DAT_00AE5720, DAT_00AE52EC;
char *__fastcall FUN_0041CCB0(char *) throw();
class FeslObject
{
  public:
    void FUN_0041E2D0(int) throw();
    void FUN_004362B0(int) throw();
    void FUN_0041E300(int) throw(); // 0x0041E300
    void FUN_00433310(int) throw(); // 0x00433310
};
class Fesl_Buffer
{
  public:
    int unk0[0x34 / 4];
    Fesl_Buffer *Reset() throw();
};
namespace Physics
{
class Fesl440MemoryReadStream
{
  public:
    void vfunction8(const char *) throw();
};
} // namespace Physics
class Fesl440Stub
{
  public:
    void NoOp_4(const char *) throw();
};
struct Fesl440Node
{
    Fesl440Node *next, *prev;
    Physics::Fesl440MemoryReadStream alloc;
    __forceinline void init()
    {
        next = 0;
        _ReadWriteBarrier();
        prev = 0;
        alloc.vfunction8("EASTL list");
        next = this;
        prev = this;
    }
};
__forceinline void initList(Fesl440Node *n, int **table)
{
    *table = &DAT_00AE570C;
    _ReadWriteBarrier();
    n->init();
}

void operator delete(void *) throw();
namespace FESL
{
void Free(void *, int);
}
// Stand-in interface types identified only by their observed vtables.
// Source class names are unknown; these labels are not name proposals.
namespace FeslInterfaces
{
class Fesl440TableA
{
  public:
    Fesl440TableA()
    {
    }
    virtual ~Fesl440TableA() throw()
    {
    }
    virtual void vf04(int) = 0;
};
class Fesl440TableB
{
  public:
    Fesl440TableB()
    {
    }
    virtual ~Fesl440TableB() throw()
    {
    }
    virtual void vf04() = 0;
    virtual void vf08(int) = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20(int) = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
};
} // namespace FeslInterfaces
class __declspec(novtable) Fesl440Table
{
  public:
    virtual ~Fesl440Table() throw()
    {
    }
};
class FeslObjectCtor : public Fesl440Table, public FeslInterfaces::Fesl440TableA, public FeslInterfaces::Fesl440TableB
{
  public:
    int unkC;
    char area10[0x28];
    int unk38, unk3C, unk40, unk44, unk48, unk4C;
    int *unk50;
    Fesl440Node n54;
    int *unk60;
    Fesl440Node n64;
    int *unk70;
    Fesl440Node n74;
    int *unk80;
    Fesl440Node n84;
    int *unk90;
    Fesl440Node n94;
    int *unkA0;
    Fesl_Buffer bufferA4;
    int unkD8, unkDC, unkE0, unkE4, unkE8;
    Physics::Fesl440MemoryReadStream allocEC;
    int unkF0;
    Fesl440Node nF4, n100;

    FeslObjectCtor(int);
    virtual ~FeslObjectCtor() throw();
    virtual void vf04(int);
    virtual void vf04();
    virtual void vf08(int);
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(int);
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    static void operator delete(void *p, unsigned n)
    {
        FESL::Free(p, n);
    }
};
// Initializes the object, its lists, buffer, and registrations.

struct FeslOwner
{
    int pad0[41];
    int *first;
    int *last;
    void FUN_00440240(int value);
};

typedef struct
{
    void *FUN_0041CE80(unsigned, int);
    void FUN_0041CEC0(void *, int);
    int unk0;
    int *unk4;
    __forceinline void release(int *p, int *end)
    {
        if (p != unk4)
            FUN_0041CEC0(p, (end - p) * 4);
    }
} FeslAllocator;
struct FeslArray
{
    int *first, *last, *end;
    FeslAllocator allocator;
};
__forceinline void backward(int *first, int *last, int *dest)
{
    int bytes = (char *)last - (char *)first;
    memmove(dest - (last - first), first, bytes);
}
// Inserts an element into a growable array.

// A list sentinel; 0x0043A8C0 frees its nodes.
struct FeslRecordList
{
    void FUN_0043A8C0();
    FeslRecordList *next;
    FeslRecordList *prev;
};
struct FeslContainer
{
    int pad[33];
    FeslRecordList list;
    void Init();
};

struct FeslGlobal
{
    int pad[0x110 / 4];
    int FUN_00440070(int);
};
void *FUN_0041E210(unsigned);

namespace FESL
{
class Fesl440Class
{
  public:
    void Destroy();
    Fesl440Class *Release(unsigned char flags);
};
void Free(void *p, int size);
} // namespace FESL

class PhysicsMemoryReadStream
{
  public:
    int unk0;
    void vfunction8(const char *data);
};
class BufferTail
{
  public:
    void FUN_00440760(const char *data);
};
class FeslBuffer
{
  public:
    int unk0, unk4, unk8;
    PhysicsMemoryReadStream stream;
    BufferTail tail;
    FeslBuffer *FUN_00433270(const char *first, const char *last);
    FeslBuffer *FUN_00440910(const char **data);
};

struct FeslStorage
{
    char *begin;
    char *end;
    FeslStorage *FUN_0042A250(char *, char *);
};
struct Fesl440Input
{
    int unk[16];
};
struct Fesl440Owner
{
    int unk[15];
    int unk3C;
    Fesl440Owner *FUN_0043C190(const Fesl440Input *);
};
struct Tail
{
    int unk[4];
    char unk10;
    Tail *FUN_0043FD80(const Tail *);
};
struct Fesl440Record
{
    FeslStorage storage;
    int pad08[2];
    Fesl440Owner owner;
    Tail tail;
    Fesl440Record *FUN_00440950(const Fesl440Record *);
};
// Assignment: copies storage, owner data, and trailing fields from another
// record.

class FeslContext
{
  public:
    void FUN_004422B0(void *node);
};
class ContextAt18
{
  public:
    void __thiscall FUN_0041CEC0(void *p, int n);
};
// Iteratively walks child links and releases each node.

extern int DAT_00AE5858;

struct FeslValue
{
    int vtable;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    FeslValue(const FeslValue &other) throw()
        : vtable((int)&DAT_00AE5858), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10), unk14(other.unk14)
    {
    }
    bool FUN_004424F0(const FeslValue &other);
};

struct FeslRBNode
{
    FeslRBNode *left;
    FeslRBNode *right;
    FeslRBNode *parent;
    unsigned char color;
    unsigned char pad[3];
    FeslValue value;
};

struct FeslTreeAllocator
{
    void *FUN_0041CE80(unsigned size, int flags);
};

void __cdecl FUN_00421200(FeslRBNode *node, FeslRBNode *parent, void *head, int left);

struct FeslRBIterator
{
    FeslRBNode *mpNode;
    FeslRBIterator(FeslRBNode *n) : mpNode(n)
    {
    }
};

struct FeslRBTree
{
    int unk00;
    FeslRBNode *head;
    FeslRBNode *first;
    FeslRBNode *root;
    int unk10;
    int count;
    FeslTreeAllocator allocator;
    FeslRBIterator FUN_00442370(FeslRBNode *position, FeslValue *value, bool flag);
};

// Allocates and inserts a new red-black tree node at position, returning an
// iterator to it.

// From src/ThirdParty_Fesl/0x00440070_FUN_00440070.cpp
// FUNCTION: 0x00440070
FeslObjectCtor::FeslObjectCtor(int value)
{
    FUN_0041CCB0(area10);
    initList(&n54, &unk50);
    unk60 = &DAT_00AE5760;
    n64.init();
    unk70 = &DAT_00AE5720;
    n74.init();
    unk80 = &DAT_00AE570C;
    n84.init();
    unk90 = &DAT_00AE5720;
    n94.init();
    unkA0 = &DAT_00AE52EC;
    bufferA4.Reset();

    unkD8 = 0;
    unkDC = 0;
    _ReadWriteBarrier();
    unkE0 = 0;
    unkE4 = 0;
    unkE8 = 0;
    allocEC.vfunction8("EASTL vector");
    ((Fesl440Stub *)&allocEC)->NoOp_4("EASTL vector_map");
    nF4.init();
    n100.init();

    unk3C = value;
    unk38 = 0;
    unk40 = 0;
    unk44 = 0;
    unk4C = 0;
    unk48 = 1;
    reinterpret_cast<FeslObject *>(DAT_00C1DA20)->FUN_004362B0((int)(FeslInterfaces::Fesl440TableB *)this);
    reinterpret_cast<FeslObject *>(DAT_00C1D9E4)->FUN_0041E2D0((int)(FeslInterfaces::Fesl440TableA *)this);
}

// From src/ThirdParty_Fesl/0x00440240_FUN_00440240.cpp
// FUNCTION: 0x00440240
void FeslOwner::FUN_00440240(int value)
{
    int *p = first;
    int *end = last;
    if (p == end)
        return;
    do
    {
        if (*p == value)
        {
            *p = 0;
            return;
        }
        ++p;
    } while (p != end);
}

// From src/ThirdParty_Fesl/0x00440270_FUN_00440270.cpp
// FUNCTION: 0x00440270
void FUN_00440270()
{
    FUN_00437C20(0);
}

// From src/ThirdParty_Fesl/0x00440280_FUN_00440280.cpp
// FUNCTION: 0x00440280
void __fastcall FUN_00440280(FeslArray *self, void *, int *pos, int *value)
{
    int *last = self->last;
    if (last != self->end)
    {
        int *source = value;
        if (value >= pos && value < last)
            source = value + 1;
        if (last)
            *last = last[-1];
        backward(pos, self->last - 1, self->last);
        *pos = *source;
        ++self->last;
    }
    else
    {
        int count = last - self->first;
        int capacity;
        if (count != 0)
            capacity = count + count;
        else
            capacity = 1;
        int *dst = capacity ? (int *)self->allocator.FUN_0041CE80(capacity * 4, 0) : 0;
        int n = (char *)pos - (char *)self->first;
        int *p = (int *)memmove(dst, self->first, n) + (n >> 2);
        if (p)
            *p = *value;
        n = (char *)self->last - (char *)pos;
        int *finish = (int *)memmove(p + 1, pos, n) + (n >> 2);
        if (self->first)
            self->allocator.release(self->first, self->end);
        self->first = dst;
        self->last = finish;
        self->end = dst + capacity;
    }
}

// From src/ThirdParty_Fesl/0x00440410_FUN_00440410.cpp
// FUNCTION: 0x00440410
void FeslContainer::Init()
{
    FeslRecordList *p = &list;
    p->FUN_0043A8C0();
    p->next = p;
    p->prev = p;
}

// From src/ThirdParty_Fesl/0x004405D0_FUN_004405D0.cpp
// FUNCTION: 0x004405D0
int FUN_004405D0(int param)
{
    FeslGlobal *p = (FeslGlobal *)FUN_0041E210(0x110);
    if (p != 0)
        return p->FUN_00440070(param);
    return 0;
}

// Unregisters both receivers and clears the counters (0x00440450).
FeslObjectCtor::~FeslObjectCtor() throw()
{
    reinterpret_cast<FeslObject *>(DAT_00C1D9E4)->FUN_0041E300((int)(FeslInterfaces::Fesl440TableA *)this);
    reinterpret_cast<FeslObject *>(DAT_00C1DA20)->FUN_00433310((int)(FeslInterfaces::Fesl440TableB *)this);
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
}

// From src/ThirdParty_Fesl/0x00440880_FUN_00440880.cpp
// FUNCTION: 0x00440880
FESL::Fesl440Class *FESL::Fesl440Class::Release(unsigned char flags)
{
    this->Destroy();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x110);
    return this;
}

// From src/ThirdParty_Fesl/0x00440910_FUN_00440910.cpp
// FUNCTION: 0x00440910
FeslBuffer *FeslBuffer::FUN_00440910(const char **data)
{
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    stream.vfunction8((const char *)(data + 3));
    FUN_00433270(data[0], data[1]);
    tail.FUN_00440760((const char *)(data + 4));
    return this;
}

// From src/ThirdParty_Fesl/0x00440950_FUN_00440950.cpp
// FUNCTION: 0x00440950
Fesl440Record *Fesl440Record::FUN_00440950(const Fesl440Record *other)
{
    if (other != this)
        storage.FUN_0042A250(other->storage.begin, other->storage.end);
    const Fesl440Owner *s = &other->owner;
    Fesl440Owner *d = &owner;
    d->FUN_0043C190((const Fesl440Input *)s);
    d->unk3C = s->unk3C;
    const Tail *st = (const Tail *)(s + 1);
    Tail *dt = (Tail *)(d + 1);
    dt->FUN_0043FD80(st);
    dt->unk10 = st->unk10;
    return this;
}

// From src/ThirdParty_Fesl/0x004422B0_FUN_004422B0.cpp
// FUNCTION: 0x004422B0
void FeslContext::FUN_004422B0(void *node)
{
    while (node != 0)
    {
        FUN_004422B0(*(void **)node);
        void *next = *((void **)node + 1);
        ((ContextAt18 *)((char *)this + 0x18))->FUN_0041CEC0(node, 0x14);
        node = next;
    }
}

// From src/ThirdParty_Fesl/0x00442370_FUN_00442370.cpp
// FUNCTION: 0x00442370
FeslRBIterator FeslRBTree::FUN_00442370(FeslRBNode *position, FeslValue *value, bool flag)
{
    int insertLeft = (!flag && position != (FeslRBNode *)&head && !value->FUN_004424F0(position->value)) ? 1 : 0;
    FeslRBNode *node = (FeslRBNode *)allocator.FUN_0041CE80(sizeof(FeslRBNode), 0);
    new (&node->value) FeslValue(*value);
    FUN_00421200(node, position, &head, insertLeft);
    ++count;
    return FeslRBIterator(node);
}

int DAT_00AE5720 = 4440272;
int DAT_00AE5760 = 4456512;
int DAT_00AE570C = 4440224;
int DAT_00AE5858 = 4465200;
