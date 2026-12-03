// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include <intrin.h>
#include "Stub.h"
#include <string.h>
#include <new>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/FeslUnknown_004424B0.h"

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);
template <>
eastl::vector<eastl::pair<eastl::string, Fesl::FeslUnknown_0043C3A0>, eastl::allocator> &eastl::
    vector<eastl::pair<eastl::string, Fesl::FeslUnknown_0043C3A0>, eastl::allocator>::operator=(
        const eastl::vector<eastl::pair<eastl::string, Fesl::FeslUnknown_0043C3A0>, eastl::allocator> &x);
template <> void eastl::string::RangeInitialize(const char *pBegin, const char *pEnd);

namespace Fesl
{
__forceinline FeslUnknown_00439950::~FeslUnknown_00439950()
{
}
__forceinline FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0()
{
}
__forceinline FeslUnknown_0043C330::FeslUnknown_0043C330(const FeslUnknown_0043C330 &other)
    : FeslUnknown_00439950(other)
{
    unk3C = other.unk3C;
    entries = other.entries;
}
} // namespace Fesl

char *FUN_0043CBE0(char *, char *, char *);
// A 0x88-byte achievement record: its key string, then the mapped value.
typedef eastl::pair<eastl::string, Fesl::FeslUnknown_0043C3A0> RecordPair;
struct RecordVector
{
    char pad[0x40];
    RecordPair *first;
    RecordPair *last;
    void FUN_004407C0();
};
// Removes inactive 0x88-byte records from the range.

struct GroupEntry
{
    __forceinline GroupEntry(const GroupEntry &other) : first(other.first), second(other.second)
    {
    }
    eastl::string first;
    Fesl::FeslUnknown_0043C330 second;
};
// Copies a range of Fesl records into uninitialized storage.

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct Fesl4404OnlineFeatures;
typedef void (Fesl4404OnlineFeatures::*Method)(void *, int);
void FUN_00431FA0();
struct Payload
{
    unsigned words[4];
};
struct Fesl4404Callback
{
    void (*fn)();
    Fesl4404OnlineFeatures *context;
    Payload payload;
    __forceinline Fesl4404Callback(Fesl4404OnlineFeatures *p, Method m)
    {
        memset(&payload, 0, sizeof(payload));
        Payload source;
        memcpy(&source, &m, sizeof(m));
        source.words[2] = payload.words[2];
        source.words[3] = payload.words[3];
        fn = FUN_00431FA0;
        context = p;
        memcpy(&payload, &source, sizeof(payload));
    }
};
struct Request
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void *, const Fesl4404Callback &, int);
};
struct Fesl4404Class
{
    void FUN_00433700(Fesl::TxnPacket *, Fesl4404OnlineFeatures *, Method, int, int);
};
struct Service
{
    virtual Fesl4404Class *v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12(Fesl::TxnPacket *, void *, void *, unsigned);
};
struct Manager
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
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void *v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual Service *v24();
};
namespace Fesl
{
struct LegacyCommand;
extern LegacyCommand g_achiCmdAchievementStatusChange;
} // namespace Fesl
struct Fesl4404OnlineFeatures
{
    void FUN_00441FE0();
    __declspec(noalias) void FUN_0043C480(void **, unsigned *);
    void FUN_0043DA00(void *, int);
    void FUN_00442090(void *, int);
};
struct V2
{
    virtual void a();
    virtual void b();
    virtual __int64 c();
};
struct V1
{
    virtual void a();
    virtual void b();
    virtual void c();
    virtual void d();
    virtual void e();
    virtual void f();
    virtual void g();
    virtual void h();
    virtual void i();
    virtual void j();
    virtual V2 *k();
};
struct Fesl4404ClassA
{
    int pad0[13];
    Manager *manager;
    void FUN_004420E0();
};
// Registers a callback and submits the pending data or falls back to the next
// request.

struct FeslRBNode
{
    FeslRBNode *left;
    FeslRBNode *right;
    FeslRBNode *parent;
    unsigned char color;
    unsigned char pad[3];
    Fesl::FeslUnknown_004424B0 payload;
};

struct FeslTreeAllocator
{
    void *FUN_0041CE80(unsigned size, int flags);
};

struct FeslTree
{
    char pad[0x18];
    FeslTreeAllocator allocator;
    __forceinline FeslRBNode *DoCreateNode(const Fesl::FeslUnknown_004424B0 &val)
    {
        FeslRBNode *node = (FeslRBNode *)allocator.FUN_0041CE80(sizeof(FeslRBNode), 0);
        new (&node->payload) Fesl::FeslUnknown_004424B0(val);
        return node;
    }
    FeslRBNode *FUN_00442E20(FeslRBNode *src, FeslRBNode *parent);
};

// Allocates and clones a single red-black tree node and its payload, attaching
// it to parent.

struct Fesl4404TreeNode
{
    Fesl4404TreeNode *left;
    Fesl4404TreeNode *right;
    Fesl4404TreeNode *parent;
    int color;
    unsigned key;
};
struct Tree
{
    int unk0;
    Fesl4404TreeNode *head;
    Fesl4404TreeNode *first;
    Fesl4404TreeNode *root;
    int unk10;
    int count;
    struct Allocator
    {
        void *FUN_0041CE80(unsigned, int);
    } allocator;
};
struct Fesl4404Result
{
    Fesl4404TreeNode *node;
    bool inserted;
};
Fesl4404TreeNode *FUN_00421120(Fesl4404TreeNode *);
void FUN_00421200(Fesl4404TreeNode *, Fesl4404TreeNode *, void *, int);
// Inserts a key into an ordered tree if it is absent.

namespace FESL
{
void FUN_00443210();
struct Object
{
    Object *Destroy(unsigned char flags);
};
void Free(void *p, int size);
} // namespace FESL

// Runs FUN_00443210, then frees this allocation when flags bit 0 is set.

typedef struct
{
    int pad[3];
    void *value;
    void FUN_00442330(void *value);
} Unnamed;
void __fastcall FUN_00425580(unsigned char *self);

// Calls the virtual accessor, processes its field, and resets the returned
// object.

// From src/ThirdParty_Fesl/0x004407C0_FUN_004407C0.cpp
// FUNCTION: 0x004407C0
void RecordVector::FUN_004407C0()
{
    RecordPair *p = first;
    while (p != last)
    {
        if (!p->second.unk74)
        {
            RecordPair *next = p + 1;
            if (next < last)
                FUN_0043CBE0((char *)next, (char *)last, (char *)p);
            --last;
            last->~RecordPair();
        }
        else
            ++p;
    }
}

// From src/ThirdParty_Fesl/0x004409A0_FUN_004409A0.cpp
// FUNCTION: 0x004409A0
void FUN_004409A0(GroupEntry **out, GroupEntry *first, GroupEntry *last, GroupEntry *dest)
{
    *out = dest;
    for (; first != last; ++first, ++*out)
    {
        GroupEntry *p = *out;
        if (p)
            new (p) GroupEntry(*first);
    }
}

// From src/ThirdParty_Fesl/0x004420E0_FUN_004420E0.cpp
// FUNCTION: 0x004420E0
void Fesl4404ClassA::FUN_004420E0()
{

    Fesl4404OnlineFeatures *self;
    {
        Method m = &Fesl4404OnlineFeatures::FUN_0043DA00;
        Request *request = (Request *)manager->v24()->v0();
        self = (Fesl4404OnlineFeatures *)((char *)this - 8);
        request->v6(reinterpret_cast<int *>(&Fesl::g_achiCmdAchievementStatusChange), Fesl4404Callback(self, m), 0);
        void *data;
        unsigned size = 0;
        self->FUN_0043C480(&data, &size);
        unsigned length = size;
        if (length > 0)
        {
            Fesl::TxnPacket fields;
            struct
            {
                __int64 value;
                int valid;
            } key = {0, 0};
            key.value = ((V1 *)reinterpret_cast<Manager *>(DAT_00C1D9E4)->v18())->k()->c();
            key.valid = 1;
            Service *service = reinterpret_cast<Manager *>(DAT_00C1D9E4)->v24();
            service->v12(&fields, &key, data, length);
            reinterpret_cast<Manager *>(DAT_00C1D9E4)
                ->v24()
                ->v0()
                ->FUN_00433700(&fields, self, &Fesl4404OnlineFeatures::FUN_00442090, 0, 10000);
            Fesl::Allocator::GetInstance()->vf08_Free(data, 2);
            return;
        }
    }
    self->FUN_00441FE0();
}

#pragma inline_depth(0)
// Recursively processes each linked node, invokes its embedded handlers, then
// releases it. From src/ThirdParty_Fesl/0x00442330_FUN_00442330.cpp
// FUNCTION: 0x00442330
void Fesl::FeslUnknown_00442250::FUN_00442330(FeslTreeNode *node)
{
    while (node)
    {
        FUN_00442330(node->mpNodeRight);
        FeslTreeNode *next = node->mpNodeLeft;
        static_cast<Node *>(node)->value.FeslUnknown_004424B0::~FeslUnknown_004424B0();
        allocator.Free(node, sizeof(Node));
        node = next;
    }
}
#pragma inline_depth()

// From src/ThirdParty_Fesl/0x00442E20_FUN_00442E20.cpp
// FUNCTION: 0x00442E20
FeslRBNode *FeslTree::FUN_00442E20(FeslRBNode *src, FeslRBNode *parent)
{
    FeslRBNode *node = DoCreateNode(src->payload);
    node->left = 0;
    node->right = 0;
    node->parent = parent;
    node->color = src->color;
    return node;
}

// From src/ThirdParty_Fesl/0x00442F90_FUN_00442F90.cpp
// FUNCTION: 0x00442F90
void __fastcall FUN_00442F90(Tree *self, void *, Fesl4404Result *out, unsigned *key, int unused)
{
    Fesl4404TreeNode *parent = (Fesl4404TreeNode *)&self->head;
    Fesl4404TreeNode *node = self->root;
    bool less = true;
    while (node)
    {
        parent = node;
        less = *key < node->key;
        node = less ? node->right : node->left;
    }
    Fesl4404TreeNode *insertionParent = parent;
    if (less)
    {
        if (parent != self->first)
        {
            parent = FUN_00421120(parent);
        }
        else
        {
            int side = parent != (Fesl4404TreeNode *)&self->head && *key >= parent->key;
            Fesl4404TreeNode *n = (Fesl4404TreeNode *)self->allocator.FUN_0041CE80(20, 0);
            if (&n->key)
                n->key = *key;
            FUN_00421200(n, parent, &self->head, side);
            ++self->count;
            out->node = n;
            out->inserted = true;
            return;
        }
    }
    if (parent->key < *key)
    {
        int side = insertionParent != (Fesl4404TreeNode *)&self->head && *key >= insertionParent->key;
        Fesl4404TreeNode *n = (Fesl4404TreeNode *)self->allocator.FUN_0041CE80(20, 0);
        if (&n->key)
            n->key = *key;
        FUN_00421200(n, insertionParent, &self->head, side);
        ++self->count;
        out->node = n;
        out->inserted = true;
        return;
    }
    out->node = parent;
    out->inserted = false;
}

// From src/ThirdParty_Fesl/0x00443580_FUN_00443580.cpp
// FUNCTION: 0x00443580
FESL::Object *FESL::Object::Destroy(unsigned char flags)
{
    FUN_00443210();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x130);
    return this;
}

// From src/ThirdParty_Fesl/0x00443A90_FUN_00443A90.cpp
// FUNCTION: 0x00443A90
void __fastcall FUN_00443A90(void *self)
{
    typedef unsigned char *(__thiscall * Accessor)(void *);
    unsigned char *object = (*(Accessor **)self)[1](self);
    Unnamed *field = (Unnamed *)(object + 0xe0);
    field->FUN_00442330(field->value);
    FUN_00425580(object);
}
