// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <Fesl/FeslUnknown_0043C330.h>
#include <Fesl/FeslUnknown_00437630.h>
#include <Fesl/FeslUnknown_0042F830.h>
#include <Fesl/FeslUnknown_0041F960.h>
#include <Fesl/AchievementManagerListener.h>
#include <Fesl/FeslUnknown_00431810.h>
#include <Fesl/FeslUnknown_00422230.h>
#include <Fesl/FeslUnknown_00421FB0.h>
#include "Fesl/Allocator.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TitleParameters.h"
#include "TransactorImpl.h"
#include <new>
#include <string.h>
#include <Fesl/FeslUnknown_00442710.h>
#include <Fesl/FeslUnknown_0041E270.h>
extern const char *DAT_00BF1088;
extern Fesl::TitleParameters *DAT_00C1DA08;
extern Fesl::FeslUnknown_0042F830 *DAT_00C1D9E4;

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);
__forceinline Fesl::FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0()
{
}
__forceinline Fesl::FeslUnknown_00439950::~FeslUnknown_00439950()
{
}

template <> void eastl::ListBase<Fesl::FeslUnknown_004371B0, eastl::allocator>::DoClear();

template <> void eastl::ListBase<Fesl::FeslUnknown_00437920, eastl::allocator>::DoClear();

typedef Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_00436F30> AwardResults;
typedef AwardResults::Map ErrorMap;
typedef ErrorMap::base_type ErrorMapBase;
typedef ErrorMapBase::base_type ErrorTree;

template <> ErrorTree::rbtree(const allocator_type &);
template <> ErrorMap::fixed_map();
template <> int &ErrorMapBase::operator[](Fesl::FeslUnknown_00436F30 *const &);
template <> void ErrorTree::DoNukeSubtree(ErrorTree::node_type *);

template __forceinline void *eastl::allocate_memory(eastl::allocator &, size_t, size_t, size_t);
__forceinline Fesl::FeslUnknown_0043AED0::~FeslUnknown_0043AED0()
{
}
int FUN_0041E7B0(int type, int key, const char *text);

template <> inline ErrorMap::fixed_map() : base_type(fixed_allocator_type(mBuffer))
{
}

namespace Fesl
{
static __forceinline FeslUnknown_00437630 *GetAchievementManager()
{
    return static_cast<FeslUnknown_00437630 *>(DAT_00C1D9E4->GetManager0());
}

__forceinline FeslUnknown_00439950::FeslUnknown_00439950()
{
    *name = 0;
    displayName = 0;
}
__forceinline FeslUnknown_0043C3A0::FeslUnknown_0043C3A0()
{
    *key = 0;
    unk5C = -1;
    unk60 = -1;
    unk64 = 0;
    unk74 = false;
}

__forceinline FeslUnknown_004371B0::FeslUnknown_004371B0()
{
    name[0] = 0;
    text24[0] = 0;
    text44[0] = 0;
    index = -1;
}
static __forceinline void SetAwardIndex(FeslUnknown_004371B0 &award, int i)
{
    FeslUnknown_0043C330 *group = GetAchievementManager()->FUN_00439C00(award.name);
    if (i >= 0 && i < group->entries.end() - group->entries.begin())
        award.index = i;
}

// Updates owned awards from an achievement response.
// FUNCTION: 0x0043AF50
void FeslUnknown_00437630::FUN_0043AF50(FeslUnknown_0041F960 *response, int)
{
    if (!response->HasError())
    {
        FeslUnknown_00422230 reader(response);
        FeslUnknown_00421FB0 achievement;
        while (reader.FUN_004261B0(&achievement))
        {
            FeslUnknown_004371B0 *award = ownedAwards.FindOwned(achievement.group, achievement.owner.id);
            if (award)
            {
                FeslUnknown_0043C330 *group = FUN_00439C00(achievement.group);
                if (group)
                {
                    FeslUnknown_0043C3A0 *entry = group->FUN_00439AD0(achievement.name);
                    if (entry)
                    {
                        int index = entry->unk60;
                        if (award->vf0C() < index)
                            SetAwardIndex(*award, entry->unk60);
                    }
                }
            }
            else
            {
                FeslUnknown_004371B0 item;
                FeslUnknown_0043C330 *group = FUN_00439C00(achievement.group);
                if (group)
                {
                    FeslUnknown_0043C3A0 *entry = group->FUN_00439AD0(achievement.name);
                    if (entry)
                    {
                        strncpy(item.name, achievement.group, sizeof(item.name));
                        SetAwardIndex(item, entry->unk60);
                        item.owner = achievement.owner;
                        ownedAwards.values.push_back(item);
                    }
                }
            }
        }
        FeslUnknown_00437630 *manager = GetAchievementManager();
        callbacks.FUN_00438090(&AchievementManagerListener::vf24, manager->FUN_00437650(0));
    }
    else
    {
        int code = response->GetStatus();
        FeslUnknown_00437630 *manager = GetAchievementManager();
        callbacks.FUN_00438090(&AchievementManagerListener::vf24, manager->FUN_00437650(code));
    }
}

// Rebuilds available awards for the active user.
// FUNCTION: 0x0043B6F0
void FeslUnknown_00437630::FUN_0043B6F0()
{
    if (!FUN_0041E260())
        return;
    if (FUN_0041E260()->GetConnectionState() != 5 && FUN_0041E260()->GetConnectionState() != 4)
        return;
    awards.values.clear();
    for (GroupMap::iterator it = groups.begin(); it != groups.end(); ++it)
    {
        if (it->second.unk3C == 1)
        {
            FeslUnknown_004371B0 award;
            const char *name = it->second.name;
            if (!name)
                *award.name = 0;
            else
                strncpy(award.name, name, sizeof(award.name));
            FeslUnknown_00442710 *users = static_cast<FeslUnknown_00442710 *>(DAT_00C1D9E4->GetManager5());
            FeslUnknown_0041E270 *user = static_cast<FeslUnknown_0041E270 *>(users->FUN_004431A0());
            award.owner = AchievementService::Owner(user->GetUnk88());
            SetAwardIndex(award, award.FeslUnknown_004371B0::vf0C());
            awards.values.push_back(award);
        }
    }
}

// Applies the count and date from an achievement response.
// FUNCTION: 0x0043D0E0
void FeslUnknown_00437630::FUN_0043D0E0(FeslUnknown_0041F960 *response, int)
{
    if (!response->HasError())
    {
        FeslUnknown_00422230 reader(response);
        FeslUnknown_00421FB0 achievement;
        while (reader.FUN_004261B0(&achievement))
        {
            FeslUnknown_0043C3A0 value;
            GroupMap::iterator end = groups.end();
            FeslUnknown_0043C3A0 *entry;
            for (GroupMap::iterator it = groups.begin(); it != end; ++it)
            {
                entry = it->second.FUN_00439AD0(achievement.name);
                if (entry)
                    goto found;
            }
            continue;
        found:
            value.FeslUnknown_00439950::operator=(*entry);
            strcpy(value.key, entry->key);
            value.unk5C = entry->unk5C;
            value.unk60 = entry->unk60;
            value.unk64 = entry->unk64;
            value.date = entry->date;
            value.unk74 = entry->unk74;
            value.unk64 = achievement.count;
            dates.push_front(achievement.date);
            const FeslDateTime *date = &dates.front();
            if (date)
                value.date = *date;
            FUN_0043D000(value);
        }
        state = 3;
    }
    else
    {
        state = 5;
        int code = response->GetStatus();
        error = GetAchievementManager()->FUN_00437650(code);
    }
}

static __forceinline FeslUnknown_0043C3A0 *FindDefinition(GroupMap &groups, const char *key)
{
    GroupMap::iterator it = groups.begin();
    GroupMap::iterator end = groups.end();
    for (; it != end; ++it)
    {
        FeslUnknown_0043C3A0 *found = it->second.FUN_00439AD0(key);
        if (found)
            return found;
    }
    return 0;
}

__forceinline FeslUnknown_00436F30::FeslUnknown_00436F30()
{
    key[0] = 0;
    name[0] = 0;
    count = 0;
}

static __forceinline void CopyName(char *out, const char *name)
{
    if (!name)
        out[0] = 0;
    else
        strncpy(out, name, 32);
}

// Collects local achievement records and reports or submits the request.
// FUNCTION: 0x0043E900
void FeslUnknown_00437630::PrimarySlot54(const AchievementService::Owner *owner, const char **names, unsigned count)
{
    FeslUnknown_0043AED0 *list =
        static_cast<FeslUnknown_0043AED0 *>(Allocator::GetInstance()->vf07_Allocate(sizeof(FeslUnknown_0043AED0), 2));
    if (list)
        new (list) FeslUnknown_0043AED0;
    for (unsigned i = 0; i < count; ++i)
    {
        FeslUnknown_00436F30 item;
        const char *key = names[i];
        GroupMap::iterator it = groups.begin(), end = groups.end();
        for (; it != end; ++it)
        {
            FeslUnknown_0043C3A0 *entry = it->second.FUN_00439AD0(key);
            if (!entry)
                continue;
            CopyName(item.name, entry->key);
            CopyName(item.key, entry->name);
            if (owner)
                item.owner = *owner;
            list->values.push_back(item);
            break;
        }
    }
    AwardResults results;
    for (int i = 0; i < static_cast<int>(list->Count()); ++i)
    {
        FeslUnknown_00436F30 *selected = list->At(i);
        FeslUnknown_0043C3A0 copy(*FindDefinition(groups, selected->GetText()));
        if (copy.unk74)
        {
            if (!copy.unk64)
            {
                FeslUnknown_0042F830 *hub = DAT_00C1D9E4;
                copy.unk64 = 1;
                static_cast<FeslUnknown_00437630 *>(hub->GetManager0())->FUN_0043D000(copy);
            }
            else
            {
                FeslUnknown_00436F30 *key = selected;
                results.errors[key] = -712;
            }
        }
    }
    bool offline = true;
    if (FUN_0041E260())
        offline = FUN_0041E260()->GetConnectionState() != 5 && FUN_0041E260()->GetConnectionState() != 4;
    if (offline)
    {
        FUN_0041E7B0('ACHI', 'EVNG', 0);
        GetAchievementManager()->lastStatus = 0;
        typedef void (AchievementManagerListener::*Notify)(FeslUnknown_0043AED0 *, int, AwardResults *);
        Notify notify = &AchievementManagerListener::OnAchievementListReceived;
        ++callbacks.dispatchDepth;
        void **end = callbacks.entries.last;
        for (void **it = callbacks.entries.first; it != end; ++it)
            if (*it)
                (static_cast<AchievementManagerListener *>(*it)->*notify)(list, 0, &results);
        if (callbacks.extraEntry)
            (static_cast<AchievementManagerListener *>(callbacks.extraEntry)->*notify)(list, 0, &results);
        --callbacks.dispatchDepth;
        list->~FeslUnknown_0043AED0();
        Allocator::GetInstance()->vf08_Free(list, 2);
        return;
    }
    else
    {
        FeslUnknown_0041F960 request;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->FUN_0042BDF0(&request, owner, names, count, &client);
        typedef void (FeslUnknown_00437630::*Completion)(FeslUnknown_0041F960 *, FeslUnknown_0043AED0 *);
        Completion method = &FeslUnknown_00437630::FUN_0043D390;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        TransactorImpl *dispatcher = reinterpret_cast<TransactorImpl *>(service->vf00());
        dispatcher->FUN_004305B0(&request, MemberCallback(this, method), list, 10000);
    }
}

// Initializes the offline award IDs from the title configuration.
// FUNCTION: 0x00441F80
void FeslUnknown_00437630::vf04()
{
    TitleParameters *title = DAT_00C1DA08;
    const FeslUnknown_0041CBD0 *params =
        static_cast<const FeslUnknown_0041CBD0 *>(title->GetAchievementManagerParameters());
    const FeslUnknown_0041CBD0::OfflineAwardId *ids = params->GetOfflineAwardIds();
    unsigned count = params->GetOfflineAwardIdCount();
    strcpy(client.GetText(), DAT_00BF1088);
    if (!FUN_004419B0(ids, count))
        state = 2;
}

// Advances a successful request or records its mapped error code.
// FUNCTION: 0x00442090
void FeslUnknown_00437630::FUN_00442090(FeslUnknown_0041F960 *response, int)
{
    if (!response->HasError())
    {
        FUN_00441FE0();
        return;
    }
    state = 5;
    int status = response->GetStatus();
    FeslUnknown_00437630 *manager = static_cast<FeslUnknown_00437630 *>(DAT_00C1D9E4->GetManager0());
    error = manager->FUN_00437650(status);
}
} // namespace Fesl
