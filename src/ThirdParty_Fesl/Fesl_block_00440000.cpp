// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_00442250.h"
#include <intrin.h>

template <> void eastl::ListBase<Fesl::FeslUnknown_00437050, eastl::allocator>::DoClear();
#include <string.h>
#include <new>

void __stdcall FUN_00437C20(int);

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

// Allocates and inserts a new red-black tree node at position, returning an
// iterator to it.

// From src/ThirdParty_Fesl/0x00440070_FUN_00440070.cpp
// FUNCTION: 0x00440070
Fesl::AchievementManagerImpl::AchievementManagerImpl(int value)
{
    unk3C = value;
    lastStatus = 0;
    unk40 = 0;
    unk44 = 0;
    error = 0;
    state = 1;
    DAT_00C1DA20->FUN_004362B0(static_cast<FeslUnknown_0041CC70 *>(this));
    DAT_00C1D9E4->FUN_0041E2D0(static_cast<FeslUnknown_0041D440 *>(this));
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
Fesl::AchievementManagerImpl *FUN_004405D0(int param)
{
    void *p = FUN_0041E210(sizeof(Fesl::AchievementManagerImpl));
    if (p != 0)
        return new (p) Fesl::AchievementManagerImpl(param);
    return 0;
}

// From src/ThirdParty_Fesl/0x00440880_FUN_00440880.cpp
// FUNCTION: 0x00440040 Fesl::FeslUnknown_00440040::`scalar deleting destructor'
// FUNCTION: 0x00440880 Fesl::AchievementManagerImpl::`scalar deleting destructor'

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
Fesl::FeslUnknown_00442250::Iterator Fesl::FeslUnknown_00442250::FUN_00442370(FeslTreeNode *parent,
                                                                              const FeslUnknown_004424B0 &key,
                                                                              bool forceRight)
{
    int insertLeft = (!forceRight && parent != &sentinel && !(key < static_cast<Node *>(parent)->value)) ? 1 : 0;
    Node *node = static_cast<Node *>(allocator.Allocate(sizeof(Node), 0));
    new (&node->value) FeslUnknown_004424B0(key);
    FUN_00421200(node, parent, &sentinel, insertLeft);
    ++count;
    return Iterator(node);
}
