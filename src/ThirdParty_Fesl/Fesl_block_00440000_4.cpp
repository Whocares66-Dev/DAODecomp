// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include <intrin.h>
#include "Stub.h"
#include <string.h>
#include <new>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/FeslAlloc.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/UserManager.h"
#include "TransactorImpl.h"

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);
typedef eastl::vector_map<eastl::string, Fesl::FeslUnknown_0043C3A0>::base_type EntryVector;
typedef EntryVector::value_type RecordPair;
template <> EntryVector &EntryVector::operator=(const EntryVector &x);
template <>
template <>
RecordPair *eastl::copy_impl<false, std::random_access_iterator_tag>::do_copy(RecordPair *, RecordPair *, RecordPair *);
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
    indexed = other.indexed;
    entries = other.entries;
}
extern LegacyCommand g_achiCmdAchievementStatusChange;
} // namespace Fesl

struct EntryGroupHelper : Fesl::FeslUnknown_0043C330
{
    void FUN_004407C0();
};

struct GroupEntry
{
    __forceinline GroupEntry(const GroupEntry &other) : first(other.first), second(other.second)
    {
    }
    eastl::string first;
    Fesl::FeslUnknown_0043C330 second;
};

#pragma pointers_to_members(full_generality, multiple_inheritance)

struct AchievementManagerOffline : Fesl::AchievementManagerImpl
{
    __declspec(noalias) void FUN_0043C480(void **, unsigned *);
};

template <class Key>
static __forceinline void RegisterStatusHandler(Fesl::Transactor *t,
                                                void (Fesl::Transactor::*)(Key *, const int *, int),
                                                Fesl::LegacyCommand *cmd, const Fesl::MemberCallback &cb)
{
    t->FUN_00424FC0(reinterpret_cast<Key *>(cmd), reinterpret_cast<const int *>(&cb), 0);
}

struct UserEntryAccessor
{
    virtual void v0();
    virtual void v1();
    virtual __int64 GetId();
};

struct FeslTreeCopyHelper
{
    char pad[0x18];
    Fesl::ContainerAllocator allocator;
    __forceinline Fesl::FeslUnknown_00442250::Node *DoCreateNode(const Fesl::FeslUnknown_004424B0 &val)
    {
        Fesl::FeslUnknown_00442250::Node *node =
            static_cast<Fesl::FeslUnknown_00442250::Node *>(allocator.Allocate(sizeof(*node), 0));
        new (&node->value) Fesl::FeslUnknown_004424B0(val);
        return node;
    }
    Fesl::FeslUnknown_00442250::Node *FUN_00442E20(Fesl::FeslUnknown_00442250::Node *src,
                                                   Fesl::FeslUnknown_00442250::Node *parent);
};

struct KeyTreeNode : FeslTreeNode
{
    unsigned key;
};
struct KeyInsertResult;
struct KeyTree
{
    int pad0;
    FeslTreeNode sentinel;
    int count;
    Fesl::ContainerAllocator allocator;
    void Insert(KeyInsertResult *out, unsigned *key, int unused);
};
struct KeyInsertResult
{
    KeyTreeNode *node;
    bool inserted;
};

namespace FESL
{
void FUN_00443210();
struct Object
{
    Object *Destroy(unsigned char flags);
};
} // namespace FESL

void __fastcall FUN_00425580(unsigned char *self);

// From src/ThirdParty_Fesl/0x004407C0_FUN_004407C0.cpp
// Removes inactive 0x88-byte records from the range.
// FUNCTION: 0x004407C0
void EntryGroupHelper::FUN_004407C0()
{
    RecordPair *p = entries.begin();
    while (p != entries.end())
    {
        if (!p->second.binary)
        {
            entries.EntryVector::erase(p);
        }
        else
            ++p;
    }
}

// From src/ThirdParty_Fesl/0x004409A0_FUN_004409A0.cpp
// Copies a range of Fesl records into uninitialized storage.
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
// Registers a callback and submits the pending data or falls back to the next request.
// FUNCTION: 0x004420E0
void Fesl::AchievementManagerImpl::vf10()
{
    {
        typedef void (AchievementManagerImpl::*CallbackMethod)(TxnPacket *, int);
        CallbackMethod m = &AchievementManagerImpl::FUN_0043DA00;
        Transactor *request = reinterpret_cast<Transactor *>(
            static_cast<AchievementService *>(reinterpret_cast<ServiceHubImpl *>(unk3C)->GetService1())->vf00());
        {
            MemberCallback cb(this, m);
            RegisterStatusHandler(request, &Transactor::FUN_00424FC0, &g_achiCmdAchievementStatusChange, cb);
        }
        void *data;
        unsigned size = 0;
        static_cast<AchievementManagerOffline *>(this)->FUN_0043C480(&data, &size);
        unsigned length = size;
        if (length > 0)
        {
            TxnPacket fields;
            AchievementService::Owner key;
            key.id = static_cast<UserEntryAccessor *>(
                         static_cast<UserManager *>(DAT_00C1D9E4->GetManager5())->FUN_004431A0())
                         ->GetId();
            key.type = 1;
            AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
            service->FUN_0042BE90(&fields, &key, static_cast<const char **>(data), length);
            reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
                ->FUN_00433700(&fields, this, &AchievementManagerImpl::FUN_00442090, 0, 10000);
            Allocator::GetInstance()->vf08_Free(data, 2);
            return;
        }
    }
    FUN_00441FE0();
}

#pragma inline_depth(0)
// Recursively processes each linked node, invokes its embedded handlers, then releases it.
// From src/ThirdParty_Fesl/0x00442330_FUN_00442330.cpp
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
// Allocates and clones a single red-black tree node and its payload, attaching it to parent.
// FUNCTION: 0x00442E20
Fesl::FeslUnknown_00442250::Node *FeslTreeCopyHelper::FUN_00442E20(Fesl::FeslUnknown_00442250::Node *src,
                                                                   Fesl::FeslUnknown_00442250::Node *parent)
{
    Fesl::FeslUnknown_00442250::Node *node = DoCreateNode(src->value);
    node->mpNodeRight = 0;
    node->mpNodeLeft = 0;
    node->mpNodeParent = parent;
    node->mColor = src->mColor;
    return node;
}

// From src/ThirdParty_Fesl/0x00442F90_FUN_00442F90.cpp
// Inserts a key into an ordered tree if it is absent.
// FUNCTION: 0x00442F90
void KeyTree::Insert(KeyInsertResult *out, unsigned *key, int unused)
{
    KeyTreeNode *parent = static_cast<KeyTreeNode *>(&sentinel);
    KeyTreeNode *node = static_cast<KeyTreeNode *>(sentinel.mpNodeParent);
    bool less = true;
    while (node)
    {
        parent = node;
        less = *key < node->key;
        node = static_cast<KeyTreeNode *>(less ? node->mpNodeLeft : node->mpNodeRight);
    }
    KeyTreeNode *insertionParent = parent;
    if (less)
    {
        if (parent != static_cast<KeyTreeNode *>(sentinel.mpNodeLeft))
        {
            parent = static_cast<KeyTreeNode *>(FUN_00421120(parent));
        }
        else
        {
            int side = parent != static_cast<KeyTreeNode *>(&sentinel) && *key >= parent->key;
            KeyTreeNode *n = static_cast<KeyTreeNode *>(allocator.Allocate(sizeof(KeyTreeNode), 0));
            if (&n->key)
                n->key = *key;
            FUN_00421200(n, parent, &sentinel, side);
            ++count;
            out->node = n;
            out->inserted = true;
            return;
        }
    }
    if (parent->key < *key)
    {
        int side = insertionParent != static_cast<KeyTreeNode *>(&sentinel) && *key >= insertionParent->key;
        KeyTreeNode *n = static_cast<KeyTreeNode *>(allocator.Allocate(sizeof(KeyTreeNode), 0));
        if (&n->key)
            n->key = *key;
        FUN_00421200(n, insertionParent, &sentinel, side);
        ++count;
        out->node = n;
        out->inserted = true;
        return;
    }
    out->node = parent;
    out->inserted = false;
}

// From src/ThirdParty_Fesl/0x00443580_FUN_00443580.cpp
// Runs FUN_00443210, then frees this allocation when flags bit 0 is set.
// FUNCTION: 0x00443580
FESL::Object *FESL::Object::Destroy(unsigned char flags)
{
    FUN_00443210();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x130u);
    return this;
}

// From src/ThirdParty_Fesl/0x00443A90_FUN_00443A90.cpp
// Calls the virtual accessor, processes its field, and resets the returned object.
// FUNCTION: 0x00443A90
void __fastcall FUN_00443A90(void *self)
{
    typedef unsigned char *(__thiscall * Accessor)(void *);
    unsigned char *object = (*(Accessor **)self)[1](self);
    reinterpret_cast<Fesl::FeslUnknown_00442250 *>(object + 0xe0)->~FeslUnknown_00442250();
    FUN_00425580(object);
}
