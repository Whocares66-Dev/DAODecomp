// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include <EASTL/sort.h>
#include "Fesl/FeslUnknown_00429F00.h"
#include "ServiceHubImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/ExceptionListReader.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/ConnectionManagerImpl.h"
int FUN_0041E7B0(int type, int key, const char *text);
namespace Fesl
{
static __forceinline TransactionCanceller *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<TransactionCanceller *>(service->vf00()) : 0;
}
__forceinline FeslUnknown_004371B0::~FeslUnknown_004371B0()
{
    if (Transactions())
        Transactions()->CancelByOwner(this);
}
__forceinline AwardHistoryList::~AwardHistoryList()
{
}
} // namespace Fesl
typedef Fesl::FeslUnknown_004371B0 Award;
typedef eastl::list<Award>::iterator AwardIterator;
typedef bool(__cdecl *AwardOrder)(Award, Award);

// Sorts an award-list range using the supplied comparator.
// FUNCTION: 0x0043A770 eastl::insertion_sort
template void eastl::insertion_sort(AwardIterator, AwardIterator, AwardOrder);

namespace Fesl
{
static __forceinline AchievementManagerImpl *GetAchievementManager()
{
    return static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
}

static __forceinline void Notify(void (AchievementManagerListener::*callback)(FeslUnknown_004371B0 *, int),
                                 FeslUnknown_004371B0 *award, int result)
{
    AchievementManagerImpl *manager = GetAchievementManager();
    manager->callbacks.Notify2(callback, award, result);
}

static __forceinline bool IsOnline()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4);
}

// The number of award definitions in the award's group, -1 while offline.
// FUNCTION: 0x0043A260
int FeslUnknown_004371B0::vf08()
{
    if (!IsOnline())
        return -1;
    AchievementGroupEntry *group = GetAchievementManager()->FindGroup(name);
    if (group)
        return group->entries.size();
    return 0;
}

// The highest definition index with a positive count; cached in index.
// FUNCTION: 0x0043A2D0
int FeslUnknown_004371B0::vf0C()
{
    if (!IsOnline())
        return -1;
    if (FUN_004371B0())
    {
        AchievementGroupEntry *group = GetAchievementManager()->FindGroup(name);
        int best = -1;
        for (eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator it = group->entries.begin();
             it != group->entries.end(); ++it)
        {
            const AchievementDefinitionEntry &definition = it->second;
            if (definition.awardIndex > best && definition.count > 0)
                best = definition.awardIndex;
        }
        index = best;
    }
    return index;
}

// One attribute of the current definition.
// FUNCTION: 0x0043A370
bool FeslUnknown_004371B0::vf14(const char *key, char *out, unsigned size)
{
    if (!IsOnline())
        return false;
    *out = 0;
    AchievementGroupEntry *group = GetAchievementManager()->FindGroup(name);
    if (group)
    {
        int current = vf0C();
        index = current;
        return group->GetEntryAttribute(current, key, out, size);
    }
    return false;
}

// One attribute of the given definition.
// FUNCTION: 0x0043A400
bool FeslUnknown_004371B0::vf18(int i, const char *key, char *out, unsigned size)
{
    if (IsOnline())
    {
        AchievementGroupEntry *group = GetAchievementManager()->FindGroup(name);
        *out = 0;
        if (group)
            return group->GetEntryAttribute(i, key, out, size);
    }
    return false;
}

// One attribute of the group (folded with FeslUnknown_00437050::vf10, 0x0043A200).
bool FeslUnknown_004371B0::vf1C(const char *key, char *out, unsigned size)
{
    if (IsOnline())
    {
        AchievementGroupEntry *group = GetAchievementManager()->FindGroup(name);
        if (group)
            return group->GetAttribute(key, out, size);
    }
    return false;
}

// Empties the history.
// FUNCTION: 0x00439330
void FeslUnknown_004371B0::vf34()
{
    history.values.clear();
}

// Applies a pending achievement response and notifies listeners.
// FUNCTION: 0x00437190 Fesl::AchievementAwardBase::`scalar deleting destructor'

// FUNCTION: 0x0043E500
void FeslUnknown_004371B0::FUN_0043E500(TxnPacket *input, int)
{
    int status = input->GetStatus();
    ExceptionListReader stream;
    stream.index = 0;
    stream.owner = input;
    char buffer[32];
    while (!status && stream.ReadNext(buffer, sizeof(buffer), &status))
    {
    }

    if (!status)
    {
        ++index;
        if (FUN_004371B0())
        {
            AchievementManagerImpl *manager = GetAchievementManager();
            AchievementGroupEntry *group = manager->FindGroup(name);
            if (group)
            {
                AchievementDefinitionEntry *entry = group->GetEntryByIndex(index);
                if (entry)
                {
                    AchievementDefinitionEntry updated(*entry);
                    updated.count = 1;
                    GetAchievementManager()->UpsertEntry(updated);
                }
            }
        }
        FUN_0041E7B0('ACHI', 'EVNP', 0);
        AchievementManagerImpl *manager = GetAchievementManager();
        int result = manager->TranslateError(0);
        Notify(&AchievementManagerListener::vf04, this, result);
    }
    else
    {
        int code = input->GetStatus();
        AchievementManagerImpl *manager = GetAchievementManager();
        int result = manager->TranslateError(code);
        Notify(&AchievementManagerListener::vf04, this, result);
    }
}

// Applies the response that clears a pending achievement and notifies listeners.
// FUNCTION: 0x0043E640
void FeslUnknown_004371B0::FUN_0043E640(TxnPacket *input, int)
{
    int status = input->GetStatus();
    ExceptionListReader stream;
    stream.index = 0;
    stream.owner = input;
    char buffer[32];
    while (!status && stream.ReadNext(buffer, sizeof(buffer), &status))
    {
    }

    int result;
    if (!status)
    {
        if (FUN_004371B0())
        {
            AchievementManagerImpl *manager = GetAchievementManager();
            AchievementGroupEntry *group = manager->FindGroup(name);
            if (group)
            {
                AchievementDefinitionEntry *entry = group->GetEntryByIndex(index);
                if (entry)
                {
                    AchievementDefinitionEntry updated(*entry);
                    updated.count = 0;
                    GetAchievementManager()->UpsertEntry(updated);
                }
            }
        }
        FUN_0041E7B0('ACHI', 'EVND', 0);
        --index;
        AchievementManagerImpl *manager = GetAchievementManager();
        result = manager->TranslateError(0);
    }
    else
    {
        int code = input->GetStatus();
        AchievementManagerImpl *manager = GetAchievementManager();
        result = manager->TranslateError(code);
    }
    Notify(&AchievementManagerListener::vf08, this, result);
}

const char *FeslUnknown_004371B0::GetName() const
{
    return name;
}
} // namespace Fesl

// Folded fixed_map<FeslUnknown_004371B0*, int, 50> helpers (0x00439420, 0x00438600).
typedef Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_004371B0>::Map IndexedAwardErrorMap;
typedef IndexedAwardErrorMap::base_type::base_type IndexedAwardErrorTree;
template IndexedAwardErrorMap::fixed_map();
template void IndexedAwardErrorTree::DoNukeSubtree(IndexedAwardErrorTree::node_type *);
