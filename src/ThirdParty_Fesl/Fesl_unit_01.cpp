// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/Transactor.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <new>
#include <string.h>

// Starts an operation or reports an error when its argument is null.
// From src/ThirdParty_Fesl/0x0041E3B0_FUN_0041E3B0.cpp
// FUNCTION: 0x0041E3B0
void ServiceHubImpl::FUN_0041E3B0(int value, void *arg)
{
    if (arg)
    {
        theaterTransactor->stateNotifier->NotifyStateChange(2, 0);
        theaterFields.port = static_cast<short>(value);
        theaterFields.address = reinterpret_cast<int>(arg);
        theaterConnection->FUN_00426B10(reinterpret_cast<Fesl::FeslAriesAddress *>(&theaterFields), false);
    }
    else
    {
        int error = -0xcb;
        theaterTransactor->stateNotifier->NotifyStateChange(0, &error);
    }
}

// Processes expired entries and records the earliest remaining deadline.
// From src/ThirdParty_Fesl/0x0042A010_FUN_0042A010.cpp
// FUNCTION: 0x0042A010
void TransactorImpl::FUN_0042A010(unsigned now)
{
    bool clean = true;
    unsigned earliest = 0;
    unsigned count = transactions.mpEnd - transactions.mpBegin;
    if (count)
    {
        for (unsigned i = 0; i != count; ++i)
        {
            Fesl::PendingTransaction *entry = &transactions.mpBegin[i];
            if (entry->state)
            {
                unsigned entryDeadline = entry->timeout;
                if (now >= entryDeadline)
                {
                    FUN_00429F00(entry, -102);
                    clean = false;
                }
                else
                {
                    if (!earliest || earliest > entryDeadline)
                        earliest = entryDeadline;
                }
            }
        }
        if (!clean)
            return;
    }
    deadline = earliest;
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
__forceinline AttributedRecord::AttributedRecord()
{
    name[0] = 0;
    displayName = 0;
}
__forceinline AttributedRecord::~AttributedRecord()
{
}
__forceinline AchievementDefinitionEntry::AchievementDefinitionEntry()
{
    key[0] = 0;
    points = -1;
    awardIndex = -1;
    count = 0;
    binary = false;
}
__forceinline AchievementDefinitionEntry::~AchievementDefinitionEntry()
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
            ->EvalAchievements(&packet, reinterpret_cast<const AchievementService::Owner *>(a),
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
        AchievementDefinitionEntry record;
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
        record.binary = true;
        if (!input[i].group[0])
        {
            error = TranslateError(-720);
            state = 5;
            return -720;
        }
        AssignText(record.name, text);
        record.points = input[i].xboxId;
        if (record.points > 0)
            ++unk40;
        FUN_00441330(record);
    }
    return 0;
}
} // namespace Fesl

struct FeslTreeCopyHelper
{
    Fesl::UserKeySet::Node *CloneNode(Fesl::UserKeySet::Node *, Fesl::UserKeySet::Node *);
};

// Copies a tree branch and links its nodes to their new parents.
// From src/ThirdParty_Fesl/0x00442EE0_FUN_00442EE0.cpp
// FUNCTION: 0x00442EE0
FeslTreeNode *Fesl::UserKeySet::FUN_00442EE0(FeslTreeNode *srcNode, FeslTreeNode *parentNode)
{
    Node *src = static_cast<Node *>(srcNode);
    Node *parent = static_cast<Node *>(parentNode);
    Node *root = reinterpret_cast<FeslTreeCopyHelper *>(this)->CloneNode(src, parent);
    if (src->mpNodeRight)
        root->mpNodeRight = FUN_00442EE0(src->mpNodeRight, root);
    Node *p = static_cast<Node *>(src->mpNodeLeft);
    Node *prev = root;
    if (p)
    {
        do
        {
            Node *n = static_cast<Node *>(allocator.Allocate(sizeof(Node), 0));
            UserKey *value = &n->value;
            if (value)
                new (value) UserKey(p->value);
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
