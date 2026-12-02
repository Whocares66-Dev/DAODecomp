#include <string.h>

struct __single_inheritance CallbackTarget;
typedef void (CallbackTarget::*Method)(int, int);
void FUN_00437B40();
struct MethodStorage
{
    int pad0[2];
    int data[4];
    __forceinline MethodStorage(Method member)
    {
        memset(data + 1, 0, sizeof(data) - sizeof(data[0]));
        memcpy(data, &member, sizeof(member));
    }
};
struct Fesl4385Callback
{
    void (*fn)();
    CallbackTarget *object;
    int data[4];
    __forceinline Fesl4385Callback(CallbackTarget *target, Method member)
    {
        object = target;
        *(volatile int *)data = 0;
        MethodStorage storage(member);
        memcpy(data, storage.data, sizeof(data));
        fn = FUN_00437B40;
    }
};
struct FeslInterface
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8(int, const Fesl4385Callback &, int, int);
};
// Forwards arguments and a bound two-argument callback to virtual slot 2.

namespace Fesl
{
struct FeslDate
{
    virtual void vf00();
    ~FeslDate()
    {
    }
    int unk4;
};
} // namespace Fesl
namespace Fesl
{
struct Fesl4385FeslDateTime : FeslDate
{
    ~Fesl4385FeslDateTime()
    {
    }
    int unk8;
};
} // namespace Fesl
struct Fesl4385Node
{
    Fesl4385Node *next;
    Fesl4385Node *prev;
    int pad8[4];
    Fesl::Fesl4385FeslDateTime unk18, unk24;
    int unk30[18];
};
void __stdcall FUN_0041CEC0(void *, int);
// Removes a range of linked nodes and returns the end iterator.

namespace Physics
{
class Fesl4385MemoryReadStream
{
  public:
    void vfunction8(const void *p);
};
} // namespace Physics
struct Fesl4385Sub
{
    int unk0, unk4, unk8;
    Physics::Fesl4385MemoryReadStream s;
    void FUN_00433270(void *p, unsigned n);
};
struct Fesl4385Obj
{
    Fesl4385Sub a;
    Fesl4385Sub b;
    Fesl4385Obj *FUN_00438D90(int *param, int *param2);
};

struct FeslNode
{
    FeslNode *FUN_00439C00(char *);
    FeslNode *FUN_00439AD0(char *);
    bool FUN_00439950(char *, char *, unsigned);
};
struct FeslService
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual FeslNode *v3C();
};
extern FeslService *DAT_00C1D9E4;
struct FeslRequest
{
    int unk0;
    char unk4[0x20];
    char unk24[1];
    bool FUN_0043A050(char *, char *, unsigned);
};
// Finds the two nested entries and forwards the request to the result.

struct FeslAlloc
{
    void *FUN_0041CE80(unsigned bytes, int flags);
    void FUN_0041CEC0(void *allocation, int bytes);
};

struct FeslStorage
{
    char *first;
    char *last;
    char *cap;
    FeslAlloc allocator;
};

struct FeslEntry
{
    FeslStorage first;
    FeslStorage second;
};

struct OutputIterator
{
    FeslEntry *position;
};

struct CopyResult
{
    FeslEntry *position;
    CopyResult();
};

struct CopyTag
{
    CopyTag()
    {
    }
};

CopyResult FUN_00438A30(FeslEntry *first, FeslEntry *last, OutputIterator dest, CopyTag);
FeslEntry *FUN_00438BD0(FeslEntry *first, FeslEntry *last, FeslEntry *dest);

struct FeslVector
{
    FeslEntry *begin;
    OutputIterator end;
    FeslEntry *capacityEnd;
    FeslAlloc allocator;

    void FUN_00438ED0(FeslEntry *first, FeslEntry *last);
    void FUN_0043ADA0(FeslEntry *first, FeslEntry *last, void *);
};

// Assigns a range of paired buffer entries, reusing vector storage when the
// range fits.

// From src/ThirdParty_Fesl/0x00438470_FUN_00438470.cpp
// FUNCTION: 0x00438470
void __fastcall FUN_00438470(FeslInterface *self, void *, int a, CallbackTarget *b, Method c, int d, int e)
{
    self->vf8(a, Fesl4385Callback(b, c), d, e);
}

// From src/ThirdParty_Fesl/0x004386F0_FUN_004386F0.cpp
// FUNCTION: 0x004386F0
Fesl4385Node **__fastcall FUN_004386F0(void *owner, void *, Fesl4385Node **out, Fesl4385Node *first, Fesl4385Node *last)
{
    while (first != last)
    {
        Fesl4385Node *next = first->next;
        Fesl4385Node *node = next->prev;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->unk24.Fesl::Fesl4385FeslDateTime::~Fesl4385FeslDateTime();
        node->unk18.Fesl::Fesl4385FeslDateTime::~Fesl4385FeslDateTime();
        ((void(__thiscall *)(void *, void *, int))FUN_0041CEC0)((char *)owner + 8, node, 0x78);
        first = next;
    }
    *out = last;
    return out;
}

// From src/ThirdParty_Fesl/0x00438D90_FUN_00438D90.cpp
// FUNCTION: 0x00438D90
Fesl4385Obj *Fesl4385Obj::FUN_00438D90(int *param, int *param2)
{
    a.unk0 = 0;
    a.unk4 = 0;
    a.unk8 = 0;
    a.s.vfunction8((char *)param + 0xc);
    a.FUN_00433270((void *)param[0], param[1]);
    Fesl4385Sub *pb = &b;
    pb->unk0 = 0;
    pb->unk4 = 0;
    pb->unk8 = 0;
    pb->s.vfunction8((char *)param2 + 0xc);
    pb->FUN_00433270((void *)param2[0], param2[1]);
    return this;
}

// From src/ThirdParty_Fesl/0x0043A050_FUN_0043A050.cpp
// FUNCTION: 0x0043A050
bool FeslRequest::FUN_0043A050(char *a, char *b, unsigned c)
{
    FeslNode *p = DAT_00C1D9E4->v3C();
    p = p->FUN_00439C00(unk4);
    if (p)
    {
        p = p->FUN_00439AD0(unk24);
        if (p)
            return p->FUN_00439950(a, b, c);
    }
    return false;
}

// From src/ThirdParty_Fesl/0x0043ADA0_FUN_0043ADA0.cpp
// FUNCTION: 0x0043ADA0
void FeslVector::FUN_0043ADA0(FeslEntry *first, FeslEntry *last, void *)
{
    unsigned count = last - first;
    if (count > static_cast<unsigned>(capacityEnd - begin))
    {
        FeslEntry *storage = count ? static_cast<FeslEntry *>(allocator.FUN_0041CE80(count * sizeof(FeslEntry), 0)) : 0;
        OutputIterator destination = {storage};
        FUN_00438A30(first, last, destination, CopyTag());
        FUN_00438ED0(begin, end.position);
        if (begin)
            allocator.FUN_0041CEC0(begin, (capacityEnd - begin) * sizeof(FeslEntry));
        begin = storage;
        capacityEnd = storage + count;
        end.position = storage + count;
    }
    else if (count <= static_cast<unsigned>(end.position - begin))
    {
        FeslEntry *newEnd = FUN_00438BD0(first, last, begin);
        FUN_00438ED0(newEnd, end.position);
        end.position = newEnd;
    }
    else
    {
        FeslEntry *middle = first + (end.position - begin);
        FUN_00438BD0(first, middle, begin);
        OutputIterator destination = end;
        CopyResult result = FUN_00438A30(middle, last, destination, CopyTag());
        end.position = result.position;
    }
}
