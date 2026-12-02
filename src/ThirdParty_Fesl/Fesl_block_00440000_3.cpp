// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include <intrin.h>
#include "Stub.h"
#include <string.h>
#include "Physics/IPhysicsTriggerReport.h"
#include "Fesl/Allocator.h"

typedef void(__thiscall *FeslVirtualMethod)(void *, int, int, int, int);

extern int DAT_00AE1A8C, DAT_00AE199C, DAT_00AE57B0, DAT_00AE57A8, DAT_00AE5774, DAT_00AE570C, DAT_00AE5760,
    DAT_00AE5720, DAT_00AE52EC, DAT_00AE1C00, DAT_00AE55F0;
class Fesl4403Obj
{
  public:
    void Remove(int);
};
class FeslContainer
{
  public:
    void Remove(int);
};
extern Fesl4403Obj *DAT_00C1D9E4;
extern FeslContainer *DAT_00C1DA20;
void __stdcall FUN_0041CEC0(void *, int);
struct FeslRecord
{
    char data[100];
};
void __stdcall FUN_0043F250(FeslRecord *, FeslRecord *);
class FeslList
{
  public:
    void Clear() throw();
    __forceinline ~FeslList() throw()
    {
        Clear();
    }
    int pad[3];
};
class List
{
  public:
    void FUN_0043A8C0();
    void FUN_0043F110();
};
// Two node lists (sentinel links, allocator); their destructors 0x00438530
// and 0x0043A900 free the nodes.
class FeslDateTimeList
{
  public:
    int pad[3];
    ~FeslDateTimeList() throw();
};
class FeslGroupList
{
  public:
    int pad[3];
    ~FeslGroupList() throw();
};
struct FeslAllocator
{
    int unk0;
    int *unk4;
    void FUN_0041CEC0(void *, int);
    __forceinline void release(int *p, int *const &end)
    {
        if (p != unk4)
            FUN_0041CEC0(p, (end - p) * 4);
    }
};
// Data base of the buffer identified by vtable DAT_00AE52EC.
// The table tag records identity without proposing an unknown source class
// name.
template <const int &Table> struct StorageForVtable;
template <> struct StorageForVtable<DAT_00AE52EC>
{
    int *unk4;
    int *unk8;
    int *unkC;
    FeslAllocator unk10;
    int pad18[10];
    __forceinline ~StorageForVtable() throw()
    {
        if (unk4)
            unk10.release(unk4, unkC);
    }
};
struct FeslBuffer : StorageForVtable<DAT_00AE52EC>
{
    virtual ~FeslBuffer() throw()
    {
        _ReadWriteBarrier();
        unk8 = unk4;
    }
};
// Each type is identified by its observed vtable; these are not proposed source
// names.
template <const int &Table> struct ReceiverForVtable;
template <const int &Table> struct ListBase
{
    __forceinline virtual ~ListBase() throw()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(const char *) = 0;
    virtual void *vf0C(int) = 0;
    virtual void vf10(void *) = 0;
};
template <> struct ReceiverForVtable<DAT_00AE570C> : ListBase<DAT_00AE570C>
{
    virtual ~ReceiverForVtable() throw()
    {
        list.FUN_0043A8C0();
    }
    virtual int vf04();
    virtual void *vf08(const char *);
    virtual void *vf0C(int);
    virtual void vf10(void *);
    List list;
    int pad[2];
};
template <> struct ReceiverForVtable<DAT_00AE5720> : ListBase<DAT_00AE5720>
{
    virtual ~ReceiverForVtable() throw()
    {
    }
    virtual int vf04();
    virtual void *vf08(const char *);
    virtual void *vf0C(int);
    virtual void vf10(void *);
    FeslGroupList list;
};
template <> struct ReceiverForVtable<DAT_00AE5760> : ListBase<DAT_00AE5760>
{
    virtual ~ReceiverForVtable() throw()
    {
        list.FUN_0043F110();
    }
    virtual int vf04();
    virtual void *vf08(const char *);
    virtual void *vf0C(int);
    virtual void vf10(void *);
    List list;
    int pad[2];
};
struct FeslBase
{
    virtual ~FeslBase() throw();
};
template <> struct ReceiverForVtable<DAT_00AE55F0> : FeslBase
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
};
template <> struct ReceiverForVtable<DAT_00AE1A8C>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
};
template <> struct ReceiverForVtable<DAT_00AE199C>
{
    __forceinline virtual ~ReceiverForVtable() throw()
    {
    }
};
struct FeslVector
{
    FeslRecord *begin, *end, *cap;
    int allocator;
    __forceinline ~FeslVector() throw()
    {
        typedef void(__thiscall * RangeFn)(void *, FeslRecord *, FeslRecord *);
        ((RangeFn)FUN_0043F250)(this, begin, end);
        FeslRecord **v = &begin;
        if (*v)
            ((void(__thiscall *)(void *, void *, int))FUN_0041CEC0)(v + 3, *v, (*(v + 2) - *v) * 100);
    }
};
template <>
class ReceiverForVtable<DAT_00AE57B0> : public ReceiverForVtable<DAT_00AE55F0>,
                                        public ReceiverForVtable<DAT_00AE1A8C>,
                                        public ReceiverForVtable<DAT_00AE199C>
{
  public:
    char padC[0x2c];
    int unk38, unk3C, unk40;
    char pad44[12];
    ReceiverForVtable<DAT_00AE570C> list50;
    ReceiverForVtable<DAT_00AE5760> list60;
    ReceiverForVtable<DAT_00AE5720> list70;
    ReceiverForVtable<DAT_00AE570C> list80;
    ReceiverForVtable<DAT_00AE5720> list90;
    FeslBuffer bufferA0;
    FeslVector vectorE0;
    int unkF0;
    FeslDateTimeList listF4;
    FeslList list100;
    virtual ~ReceiverForVtable() throw();
};
// Unregisters the object and destroys its owned lists, buffer, and vector.
// Its three vtables identify the class; no source class name is known.

#pragma intrinsic(_ReadWriteBarrier)
namespace Physics
{
struct Fesl4403MemoryReadStream
{
    int unk0;
    void vfunction8(const char *);
};
} // namespace Physics
extern int DAT_00AE5758;
struct FeslObject
{
    int unk[16];
    FeslObject(const FeslObject *);
};
struct Fesl4403Stream
{
    int *unk0;
    int pad4[14];
    int unk3C;
    int unk40[3];
    Physics::Fesl4403MemoryReadStream unk4C;
    unsigned char unk50;
    void FUN_0043FD80(const int *);
    Fesl4403Stream *FUN_00440760(const Fesl4403Stream &);
};
__forceinline void init(int *v)
{

    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    ((Physics::Fesl4403MemoryReadStream *)(v + 3))->vfunction8("EASTL vector");
    ((Stub *)(v + 3))->NoOp_4("EASTL vector_map");
}
__forceinline void copy(int *dst, const int *src)
{
    ((Fesl4403Stream *)dst)->FUN_0043FD80(src);
    unsigned char flag = *((const unsigned char *)src + 16);
    _ReadWriteBarrier();
    *((unsigned char *)dst + 16) = flag;
}
// Copies the base and the embedded vector map.

struct FeslStorage
{
    char *begin;
    char *end;
    FeslStorage *FUN_0042A250(char *, char *);
};
struct Fesl4403Owner
{
    char pad[0x3c];
    Fesl4403Owner *FUN_0043C190(const int *);
};
struct Tail
{
    char pad[0x10];
    void FUN_0043FD80(const int *);
};

// Inserts a value into an ordered tree if it is absent.

struct Fesl4403ObjA
{
    char pad0[0x34];
    char unk34[0x80];
    char padB4[4];
    unsigned unkB8;
    unsigned unkBC;
    void Set(char *, unsigned, unsigned);
};
// Copies a string into the object and stores two values.

struct Key
{
    int a, b;
};
struct Fesl4403Item
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void GetKey(Key *);
};
struct Fesl4403Node
{
    virtual void f0();
    virtual Fesl4403Item *Get();
    Fesl4403Node *next;
};

// Searches the linked items for a matching nonzero key.

void __cdecl operator delete(void *) throw();

namespace Physics
{
}

struct Copy36
{
    int values[9];
};
#pragma pack(push, 1)
typedef struct
{
    int unk0;
    char unk4[128];
    int unk84;
    int unk88, unk8C, unk90, unk94, unk98;
    char unk9C[12];
    unsigned char unkA8;
    char padA9[7];
    int unkB0, unkB4;
    char unkB8;
    Copy36 unkB9;
    unsigned char unkDD;
    void *FUN_00442970(const void *source);
} Data;
#pragma pack(pop)
// Copies the populated fields of an object.

extern void *__fastcall FUN_00420DC0(int *, void *, unsigned);
extern int DAT_00AE59C0;
extern int DAT_00AE59B0;
struct Node12
{
    int *vtable;
    Node12 *next;
    int unk8;
};
struct Node264
{
    int *vtable;
    Node264 *next;
    int unk8[64];
};
// Allocates a block of nodes and links them into a free list.

struct FeslVtable
{
    void *slots[13];
    void(__thiscall *invoke)(void *, int, int, int, int);
};
// Forwards three arguments to virtual slot 0x34 with a zero third argument.

struct FeslValue
{
    int unk0, unk4;
    __int64 unk8, unk10;
};
struct FeslOwnerLink;
struct FeslInsertResult
{
    FeslOwnerLink *node;
    bool inserted;
};
struct FeslTree
{
    int unk0;
    FeslOwnerLink *head;
    FeslOwnerLink **FUN_00442250(FeslOwnerLink **, FeslValue *);
};
struct FeslBufferOwner
{
    virtual void f0();
    virtual FeslBufferOwner *f1();
    int pad[0x37];
    FeslTree tree;
};
struct FeslOwnerLink
{
    virtual void f0();
    virtual FeslBufferOwner *f1();
    FeslOwnerLink *next;
};
struct OwnerSet
{
    void FUN_00442F90(FeslInsertResult *out, FeslBufferOwner **key, int unused);
};
struct FeslOwnerList
{
    int pad[6];
    FeslOwnerLink *head;
    void FUN_004435B0(FeslValue *value, OwnerSet *set);
};

struct Src
{
    int pad[16];
};
struct FeslFields
{
    int pad[16];
    void *FUN_00424460(unsigned char *, int);
    void FUN_004244C0();
};
struct Fesl_Holder
{
    void FUN_00443B80(Src *, const int *);
    void FUN_00443E60(int *, unsigned, int *, const int *);
};
struct FeslService
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(FeslFields *, int, int, void *, unsigned);
    virtual void v10(FeslFields *, int, int, int *, unsigned, int, int);
};
struct FeslTop
{
    virtual void v0();
    virtual FeslService *v1();
};
FeslTop *FUN_0041E250();
struct Fesl4403Pair
{
    int a, b;
};

// From src/ThirdParty_Fesl/0x00440450_FUN_00440450.cpp
// FUNCTION: 0x00440450
ReceiverForVtable<DAT_00AE57B0>::~ReceiverForVtable() throw()
{
    DAT_00C1D9E4->Remove((int)(ReceiverForVtable<DAT_00AE1A8C> *)this);
    DAT_00C1DA20->Remove((int)(ReceiverForVtable<DAT_00AE199C> *)this);
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
}

// From src/ThirdParty_Fesl/0x00440760_FUN_00440760.cpp
// FUNCTION: 0x00440760
Fesl4403Stream *Fesl4403Stream::FUN_00440760(const Fesl4403Stream &other)
{
    ((FeslObject *)this)->FeslObject::FeslObject((const FeslObject *)&other);
    unk0 = &DAT_00AE5758;
    init(unk40);
    unk3C = other.unk3C;
    copy(unk40, other.unk40);
    return this;
}

// From src/ThirdParty_Fesl/0x00440AD0_FUN_00440AD0.cpp
// FUNCTION: 0x00440AD0
int *FUN_00440AD0(int *a, int *b, int *c)
{
    if (b != a)
    {
        int *q = c + 0x13;
        int *p = b + 0x13;
        do
        {
            b = b + -0x19;
            c = c + -0x19;
            p = p + -0x19;
            q = q + -0x19;
            if (b != c)
                ((FeslStorage *)c)->FUN_0042A250((char *)*b, (char *)p[-0x12]);
            ((Fesl4403Owner *)(q - 0xf))->FUN_0043C190(p - 0xf);
            q[0] = p[0];
            ((Tail *)(q + 1))->FUN_0043FD80(p + 1);
            *((char *)q + 0x14) = *((char *)p + 0x14);
        } while (b != a);
    }
    return c;
}

// From src/ThirdParty_Fesl/0x00442950_FUN_00442950.cpp
// FUNCTION: 0x00442950
Physics::IPhysicsTriggerReport *Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags)
{
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x00442970_FUN_00442970.cpp
// FUNCTION: 0x00442970
void *Data::FUN_00442970(const void *source)
{
    Data *dst = this;
    const Data *src = (const Data *)source;
    for (int i = 0; i < 128; ++i)
        dst->unk4[i] = src->unk4[i];
    dst->unk88 = src->unk88;
    dst->unk8C = src->unk8C;
    dst->unk90 = src->unk90;
    dst->unk94 = src->unk94;
    dst->unk98 = src->unk98;
    for (int j = 0; j < 12; ++j)
        dst->unk9C[j] = src->unk9C[j];
    dst->unkA8 = src->unkA8;
    dst->unkB0 = src->unkB0;
    dst->unkB4 = src->unkB4;
    dst->unkB8 = src->unkB8;

    dst->unkB9 = src->unkB9;
    dst->unkDD = src->unkDD;
    return dst;
}

// From src/ThirdParty_Fesl/0x004435B0_FUN_004435B0.cpp
// Adds every listed owner whose tree holds the value to the given set.
// FUNCTION: 0x004435B0
void FeslOwnerList::FUN_004435B0(FeslValue *value, OwnerSet *set)
{
    if (!value)
        return;
    FeslOwnerLink *first = head;
    if (first)
    {
        FeslOwnerLink *node = first;
        do
        {
            FeslBufferOwner *entry = 0;
            if (node)
            {
                entry = node->f1();
                node = node->next;
            }
            FeslOwnerLink *it;
            FeslTree *tree = &entry->tree;
            tree->FUN_00442250(&it, value);
            if (it != (FeslOwnerLink *)&tree->head)
            {
                unsigned flag;
                *(bool *)&flag = false;
                FeslInsertResult result;
                FeslBufferOwner *e = entry;
                set->FUN_00442F90(&result, &e, flag);
            }
        } while (node);
    }
}

// From src/ThirdParty_Fesl/0x00443E60_FUN_00443E60.cpp
// Builds a request from one or two arrays and submits it.
// FUNCTION: 0x00443E60
void Fesl_Holder::FUN_00443E60(int *a, unsigned count, int *b, const int *values)
{
    FeslFields fields;
    unsigned char *mem;
    if (!b)
    {
        unsigned size = count * 0x50 + 0x100;
        mem = (unsigned char *)Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2);
        fields.FUN_00424460(mem, size);
        FUN_0041E250()->v1()->v10(&fields, 0, 0, a, count, 0, 0);
        FUN_00443B80((Src *)&fields, values);
    }
    else
    {
        unsigned size = count * 0x70 + 0x100;
        mem = (unsigned char *)Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2);
        fields.FUN_00424460(mem, size);
        Fesl4403Pair *pairs = (Fesl4403Pair *)Fesl::Allocator::GetInstance()->vf07_Allocate(count * 8, 2);
        for (unsigned i = 0; i < count; i++)
        {
            pairs[i].a = b[i];
            pairs[i].b = a[i];
        }
        FUN_0041E250()->v1()->v9(&fields, 0, 0, pairs, count);
        FUN_00443B80((Src *)&fields, values);
        Fesl::Allocator::GetInstance()->vf08_Free(pairs, 2);
    }
    Fesl::Allocator::GetInstance()->vf08_Free(mem, 2);
    fields.FUN_004244C0();
}
