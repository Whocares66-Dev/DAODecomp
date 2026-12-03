// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/Transactor.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include <new>
#include <string.h>

struct FeslU01Callback
{
    virtual void f0();
    virtual void f1();
    virtual void f2(int, int *);
};
struct Operation
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(void *, int);
};
struct FeslU01Context
{
    char pad[0x33c0];
    FeslU01Callback *callback;
};
typedef struct
{
    char pad[0xf0];
    Operation *operation;
    FeslU01Context *context;
    int pendingValue;
    void *pendingArg;
    short pendingCode;
    void FUN_0041E3B0(int, void *);
} FeslObject;
// Starts an operation or reports an error when its argument is null.
// From src/ThirdParty_Fesl/0x0041E3B0_FUN_0041E3B0.cpp
// FUNCTION: 0x0041E3B0
void FeslObject::FUN_0041E3B0(int value, void *arg)
{
    if (arg)
    {
        context->callback->f2(2, 0);
        pendingCode = value;
        pendingArg = arg;
        operation->f4(&pendingValue, 0);
    }
    else
    {
        int error = -0xcb;
        context->callback->f2(0, &error);
    }
}

struct PendingSlot
{
    char pad0[4];
    int active;
    char pad08[0x48];
    unsigned deadline;
    char pad54[8];
};
class FeslContext
{
  public:
    char pad0[0x1c];
    unsigned nextDeadline;
    char pad20[0xc];
    PendingSlot *slotsBegin;
    PendingSlot *slotsEnd;
    void FUN_00429F00(PendingSlot *, int);
    void FUN_0042A010(unsigned);
};
// Processes expired entries and records the earliest remaining deadline.
// From src/ThirdParty_Fesl/0x0042A010_FUN_0042A010.cpp
// FUNCTION: 0x0042A010
void FeslContext::FUN_0042A010(unsigned now)
{
    bool clean = true;
    unsigned earliest = 0;
    unsigned count = slotsEnd - slotsBegin;
    if (count)
    {
        for (unsigned i = 0; i != count; ++i)
        {
            PendingSlot *entry = (PendingSlot *)((char *)slotsBegin + i * sizeof(PendingSlot));
            if (entry->active)
            {
                unsigned deadline = entry->deadline;
                if (now >= deadline)
                {
                    FUN_00429F00(entry, -102);
                    clean = false;
                }
                else
                {
                    if (!earliest || earliest > deadline)
                        earliest = deadline;
                }
            }
        }
        if (!clean)
            return;
    }
    nextDeadline = earliest;
}

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

static __forceinline void AssignText(char (&text)[32], const char *source)
{
    if (!source)
        text[0] = 0;
    else
        strncpy(text, source, sizeof(text));
}

namespace Fesl
{
__forceinline FeslUnknown_00439950::FeslUnknown_00439950()
{
    name[0] = 0;
    displayName = 0;
}
__forceinline FeslUnknown_00439950::~FeslUnknown_00439950()
{
}
__forceinline FeslUnknown_0043C3A0::FeslUnknown_0043C3A0()
{
    key[0] = 0;
    unk5C = -1;
    unk60 = -1;
    unk64 = 0;
    unk74 = false;
}
__forceinline FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0()
{
}

// Sends a constructed request through the Fesl service when its state permits.
// From src/ThirdParty_Fesl/0x004377D0_FUN_004377D0.cpp
// FUNCTION: 0x004377D0
void AchievementManagerImpl::PrimarySlot5C(int a, int b, int c)
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        TxnPacket packet;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->FUN_0042BF20(&packet, reinterpret_cast<const AchievementService::Owner *>(a),
                           reinterpret_cast<const char **>(b), c);
        reinterpret_cast<Transactor *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
            ->Send(&packet);
    }
}

// Validates both strings in each record, counts positive values, and inserts
// the records.
// From src/ThirdParty_Fesl/0x004419B0_FUN_004419B0.cpp
// FUNCTION: 0x004419B0
int AchievementManagerImpl::FUN_004419B0(const AchievementManagerParameters::OfflineAwardId *input, unsigned count)
{
    unk40 = 0;
    unk44 = count;
    for (unsigned i = 0; i < count; ++i)
    {
        FeslUnknown_0043C3A0 record;
        const char *name = input[i].id;
        const char *text = input[i].group;
        if (!input[i].id[0])
        {
            lastStatus = -720;
            error = -720;
            state = 5;
            return -720;
        }
        AssignText(record.key, name);
        record.unk74 = true;
        if (!input[i].group[0])
        {
            error = FUN_00437650(-720);
            state = 5;
            return -720;
        }
        AssignText(record.name, text);
        record.unk5C = input[i].xboxId;
        if (record.unk5C > 0)
            ++unk40;
        FUN_00441330(record);
    }
    return 0;
}
} // namespace Fesl

struct FeslTreeCopyHelper
{
    Fesl::FeslUnknown_00442250::Node *FUN_00442E20(Fesl::FeslUnknown_00442250::Node *,
                                                   Fesl::FeslUnknown_00442250::Node *);
};

// Copies a tree branch and links its nodes to their new parents.
// From src/ThirdParty_Fesl/0x00442EE0_FUN_00442EE0.cpp
// FUNCTION: 0x00442EE0
FeslTreeNode *Fesl::FeslUnknown_00442250::FUN_00442EE0(FeslTreeNode *srcNode, FeslTreeNode *parentNode)
{
    Node *src = static_cast<Node *>(srcNode);
    Node *parent = static_cast<Node *>(parentNode);
    Node *root = reinterpret_cast<FeslTreeCopyHelper *>(this)->FUN_00442E20(src, parent);
    if (src->mpNodeRight)
        root->mpNodeRight = FUN_00442EE0(src->mpNodeRight, root);
    Node *p = static_cast<Node *>(src->mpNodeLeft);
    Node *prev = root;
    if (p)
    {
        do
        {
            Node *n = static_cast<Node *>(allocator.Allocate(sizeof(Node), 0));
            FeslUnknown_004424B0 *value = &n->value;
            if (value)
                new (value) FeslUnknown_004424B0(p->value);
            n->mpNodeRight = 0;
            n->mpNodeLeft = 0;
            n->mpNodeParent = prev;
            n->mColor = p->mColor;
            prev->mpNodeLeft = n;
            if (p->mpNodeRight)
                n->mpNodeRight = FUN_00442EE0(p->mpNodeRight, n);
            p = static_cast<Node *>(p->mpNodeLeft);
            prev = n;
        } while (p);
    }
    return root;
}
