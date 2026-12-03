// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/AchievementManagerImpl.h"
#include "ServiceHubImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/ExceptionListReader.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/FeslUnknown_00421FB0.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TitleParametersImpl.h"
#include "TransactorImpl.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/ChangeRecord.h"
#include <new>
#include <string.h>
#include "Fesl/UserManagerImpl.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_00426370.h"
extern const char *DAT_00BF1E14;
extern const char *DAT_00BF1088;

template <> void eastl::string::RangeInitialize(const char *, const char *);

// This response handler inlines range initialization for freshly read text.
// The list node's string copy still calls RangeInitialize out of line.
template <>
__forceinline eastl::basic_string<char, eastl::allocator>::basic_string(const char *source,
                                                                        const eastl::allocator &allocator)
    : mpBegin(0), mpEnd(0), mpCapacity(0), mAllocator(allocator)
{
    const char *finish = source + strlen(source);
    AllocateSelf(static_cast<size_type>(finish - source) + 1);
    mpEnd = eastl::CharStringUninitializedCopy(source, finish, mpBegin);
    *mpEnd = 0;
}

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);
typedef eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> DefinitionPair;
template <>
template <>
DefinitionPair *eastl::copy_impl<false, std::random_access_iterator_tag>::do_copy(DefinitionPair *, DefinitionPair *,
                                                                                  DefinitionPair *);
__forceinline Fesl::AchievementDefinitionEntry::~AchievementDefinitionEntry()
{
}
__forceinline Fesl::AttributedRecord::~AttributedRecord()
{
}

template <> void eastl::ListBase<Fesl::FeslUnknown_004371B0, eastl::allocator>::DoClear();

typedef Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_00436F30> AwardResults;
typedef AwardResults::Map ErrorMap;
typedef ErrorMap::base_type ErrorMapBase;
typedef ErrorMapBase::base_type ErrorTree;

template <> ErrorTree::rbtree(const allocator_type &);
template <> ErrorMap::fixed_map();
template <> int &ErrorMapBase::operator[](Fesl::FeslUnknown_00436F30 *const &);
template <> void ErrorTree::DoNukeSubtree(ErrorTree::node_type *);

int FUN_0041E7B0(int type, int key, const char *text);

template <> inline ErrorMap::fixed_map() : base_type(fixed_allocator_type(mBuffer))
{
}

template <> void eastl::ListBase<Fesl::FeslUnknown_00436F30, eastl::allocator>::DoClear();

typedef Fesl::FeslUnknown_004385C0<Fesl::FeslUnknown_004371B0> IndexedAwardResults;
typedef IndexedAwardResults::Map IndexedAwardErrorMap;
typedef IndexedAwardErrorMap::base_type::base_type IndexedAwardErrorTree;
template <> IndexedAwardErrorMap::fixed_map();
template <> void IndexedAwardErrorTree::DoNukeSubtree(IndexedAwardErrorTree::node_type *);

namespace Fesl
{
static __forceinline AchievementManagerImpl *GetAchievementManager()
{
    return static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
}

__forceinline AttributedRecord::AttributedRecord()
{
    *name = 0;
    displayName = 0;
}
__forceinline AchievementDefinitionEntry::AchievementDefinitionEntry()
{
    *key = 0;
    points = -1;
    awardIndex = -1;
    count = 0;
    binary = false;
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
    AchievementGroupEntry *group = GetAchievementManager()->FindGroup(award.name);
    if (i >= 0 && i < group->entries.end() - group->entries.begin())
        award.index = i;
}

// Updates owned awards from an achievement response.
// FUNCTION: 0x0043AF50
void AchievementManagerImpl::FUN_0043AF50(TxnPacket *response, int)
{
    if (!response->HasError())
    {
        NextChunkReader reader(response);
        AchievementDefinitionRecord achievement;
        while (reader.ReadNextDefinition(&achievement))
        {
            FeslUnknown_004371B0 *award = ownedAwards.FindOwned(achievement.group, achievement.owner.id);
            if (award)
            {
                AchievementGroupEntry *group = FindGroup(achievement.group);
                if (group)
                {
                    AchievementDefinitionEntry *entry = group->FindEntry(achievement.name);
                    if (entry)
                    {
                        int index = entry->awardIndex;
                        if (award->vf0C() < index)
                            SetAwardIndex(*award, entry->awardIndex);
                    }
                }
            }
            else
            {
                FeslUnknown_004371B0 item;
                AchievementGroupEntry *group = FindGroup(achievement.group);
                if (group)
                {
                    AchievementDefinitionEntry *entry = group->FindEntry(achievement.name);
                    if (entry)
                    {
                        strncpy(item.name, achievement.group, sizeof(item.name));
                        SetAwardIndex(item, entry->awardIndex);
                        item.owner = achievement.owner;
                        ownedAwards.values.push_back(item);
                    }
                }
            }
        }
        AchievementManagerImpl *manager = GetAchievementManager();
        callbacks.Notify1(&AchievementManagerListener::vf24, manager->TranslateError(0));
    }
    else
    {
        int code = response->GetStatus();
        AchievementManagerImpl *manager = GetAchievementManager();
        callbacks.Notify1(&AchievementManagerListener::vf24, manager->TranslateError(code));
    }
}

// Rebuilds available awards for the active user.
// FUNCTION: 0x0043B6F0
void AchievementManagerImpl::FUN_0043B6F0()
{
    if (!FUN_0041E260())
        return;
    if (FUN_0041E260()->GetConnectionState() != 5 && FUN_0041E260()->GetConnectionState() != 4)
        return;
    awards.values.clear();
    for (GroupMap::iterator it = groups.begin(); it != groups.end(); ++it)
    {
        if (it->second.indexed == 1)
        {
            FeslUnknown_004371B0 award;
            const char *name = it->second.name;
            if (!name)
                *award.name = 0;
            else
                strncpy(award.name, name, sizeof(award.name));
            UserManagerImpl *users = static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
            UserInfo *user = static_cast<UserInfo *>(users->GetCurrentUser());
            award.owner = AchievementService::Owner(user->GetUnk88());
            SetAwardIndex(award, award.FeslUnknown_004371B0::vf0C());
            awards.values.push_back(award);
        }
    }
}

// Applies the count and date from an achievement response.
// FUNCTION: 0x0043D0E0
void AchievementManagerImpl::FUN_0043D0E0(TxnPacket *response, int)
{
    if (!response->HasError())
    {
        NextChunkReader reader(response);
        AchievementDefinitionRecord achievement;
        while (reader.ReadNextDefinition(&achievement))
        {
            AchievementDefinitionEntry value;
            GroupMap::iterator end = groups.end();
            AchievementDefinitionEntry *entry;
            for (GroupMap::iterator it = groups.begin(); it != end; ++it)
            {
                entry = it->second.FindEntry(achievement.name);
                if (entry)
                    goto found;
            }
            continue;
        found:
            value.AttributedRecord::operator=(*entry);
            strcpy(value.key, entry->key);
            value.points = entry->points;
            value.awardIndex = entry->awardIndex;
            value.count = entry->count;
            value.date = entry->date;
            value.binary = entry->binary;
            value.count = achievement.count;
            dates.push_front(achievement.date);
            const FeslDateTime *date = &dates.front();
            if (date)
                value.date = *date;
            UpsertEntry(value);
        }
        state = 3;
    }
    else
    {
        state = 5;
        int code = response->GetStatus();
        error = GetAchievementManager()->TranslateError(code);
    }
}

static __forceinline AchievementDefinitionEntry *FindAward(AchievementManagerImpl &manager, const char *name,
                                                           const char *group)
{
    AchievementGroupEntry *entries = manager.FindGroup(group);
    if (!entries)
        return 0;
    return entries->FindEntry(name);
}

// Processes achievement results and notifies the registered callbacks.
// FUNCTION: 0x0043D390
void AchievementManagerImpl::FUN_0043D390(TxnPacket *response, FeslUnknown_0043AED0 *list)
{
    AwardResults results;
    if (!response->HasError())
    {
        {
            ExceptionListReader errors;
            errors.owner = response;
            errors.index = 0;
            char name[32];
            name[0] = 0;
            int error = 0;
            while (errors.ReadNext(name, sizeof(name), &error))
            {
                FeslUnknown_00436F30 *award = list->Find(name);
                int value = error;
                results.errors[award] = value;
                name[0] = 0;
                error = 0;
            }
        }

        AchievementRecordReader reader(response);
        AchievementRecord achievement;
        while (reader.ReadNextAchievement(&achievement))
        {
            FeslUnknown_00436F30 *award = list->Find(achievement.name);
            award->count = achievement.count;
            award->date = achievement.date;
            AchievementDefinitionEntry copy(*FindAward(*this, award->GetName(), award->vf08()));
            if (!copy.binary && award->IsOffline())
            {
                ++copy.count;
                UpsertEntry(copy);
            }
        }
        FUN_0041E7B0('ACHI', 'EVNG', 0);
        AchievementManagerImpl *manager = GetAchievementManager();
        int status = manager->TranslateError(0);
        callbacks.Notify3(&AchievementManagerListener::OnAchievementListReceived, list, status, &results);
    }
    else if (response->GetStatus() == 0x4a4c)
    {
        AchievementManagerImpl *manager = GetAchievementManager();
        int status = manager->TranslateError(-710);
        callbacks.Notify3(&AchievementManagerListener::OnAchievementListReceived, list, status, &results);
    }
    else
    {
        int code = response->GetStatus();
        AchievementManagerImpl *manager = GetAchievementManager();
        int status = manager->TranslateError(code);
        callbacks.Notify3(&AchievementManagerListener::OnAchievementListReceived, list, status, &results);
    }

    list->~FeslUnknown_0043AED0();
    Allocator::GetInstance()->vf08_Free(list, 2);
}

static __forceinline AchievementDefinitionEntry *FindDefinition(GroupMap &groups, const char *key)
{
    GroupMap::iterator it = groups.begin();
    GroupMap::iterator end = groups.end();
    for (; it != end; ++it)
    {
        AchievementDefinitionEntry *found = it->second.FindEntry(key);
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

// Rebuilds the group's award list from its definitions (one award per definition; online, owned by the current
// user) and returns it.
// FUNCTION: 0x00440B50
void *AchievementGroup::vf0C()
{
    awards.values.clear();
    AchievementGroupEntry definitions;
    AchievementGroupEntry *group = GetAchievementManager()->FindGroup(name);
    if (group)
        definitions = *group;
    for (eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator it = definitions.entries.begin();
         it != definitions.entries.end();)
    {
        FeslUnknown_00436F30 award;
        CopyName(award.key, it->second.name);
        CopyName(award.name, it->second.key);
        award.count = it->second.count;
        if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
            award.owner = AchievementService::Owner(
                static_cast<UserInfo *>(static_cast<UserManager *>(DAT_00C1D9E4->GetManager5())->GetCurrentUser())
                    ->GetUnk88());
        if (&it->second.date)
            award.date = it->second.date;
        awards.values.push_back(award);
        ++it;
    }
    return &awards;
}

// The number of award definitions in this group.
// FUNCTION: 0x0043A1C0
int AchievementGroup::vf08()
{
    AchievementGroupEntry *group = GetAchievementManager()->FindGroup(name);
    if (group)
        return group->entries.size();
    return 0;
}

// Looks up one attribute of this group's definition while connected.
// FUNCTION: 0x0043A200
bool AchievementGroup::vf10(char *key, char *out, unsigned size)
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        AchievementGroupEntry *group = GetAchievementManager()->FindGroup(name);
        if (group)
            return group->GetAttribute(key, out, size);
    }
    return false;
}

// Asks the achievement service for this group's awards of the local user while connected.
// FUNCTION: 0x00437050
void AchievementGroup::vf14()
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        unsigned char buffer[256];
        TxnPacket request(buffer, sizeof(buffer));
        const char *group = name;
        AchievementService::Owner owner;
        owner.id = static_cast<UserInfo *>(static_cast<UserManager *>(DAT_00C1D9E4->GetManager5())->GetCurrentUser())
                       ->GetUnk88();
        owner.type = 1;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->EvalAchievementsByGroup(&request, &owner, &group, 1);
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        reinterpret_cast<TransactorImpl *>(service->vf00())->Send(&request);
    }
}

// Collects local achievement records and reports or submits the request.
// FUNCTION: 0x0043E900
void AchievementManagerImpl::PrimarySlot54(const AchievementService::Owner *owner, const char **names, unsigned count)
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
            AchievementDefinitionEntry *entry = it->second.FindEntry(key);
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
        AchievementDefinitionEntry copy(*FindDefinition(groups, selected->GetName()));
        if (copy.binary)
        {
            if (!copy.count)
            {
                ServiceHubImpl *hub = DAT_00C1D9E4;
                copy.count = 1;
                static_cast<AchievementManagerImpl *>(hub->GetManager0())->UpsertEntry(copy);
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
        TxnPacket request;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->SetAchievements(&request, owner, names, count, &client);
        typedef void (AchievementManagerImpl::*Completion)(TxnPacket *, FeslUnknown_0043AED0 *);
        Completion method = &AchievementManagerImpl::FUN_0043D390;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        TransactorImpl *dispatcher = reinterpret_cast<TransactorImpl *>(service->vf00());
        dispatcher->SendWithCallback(&request, MemberCallback(this, method), list, 10000);
    }
}

// Initializes the offline award IDs from the title configuration.
// FUNCTION: 0x00441F80
void AchievementManagerImpl::vf04()
{
    TitleParametersImpl *title = DAT_00C1DA08;
    const AchievementManagerParameters *params =
        static_cast<const AchievementManagerParameters *>(title->GetAchievementManagerParameters());
    const AchievementManagerParameters::OfflineAwardId *ids = params->GetOfflineAwardIds();
    unsigned count = params->GetOfflineAwardIdCount();
    strcpy(client.GetText(), DAT_00BF1088);
    if (!FUN_004419B0(ids, count))
        state = 2;
}

// Advances a successful request or records its mapped error code.
// FUNCTION: 0x00442090
void AchievementManagerImpl::FUN_00442090(TxnPacket *response, int)
{
    if (!response->HasError())
    {
        FUN_00441FE0();
        return;
    }
    state = 5;
    int status = response->GetStatus();
    AchievementManagerImpl *manager = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    error = manager->TranslateError(status);
}

// The dispatcher stores the x86 virtual member thunk as a single function pointer.
template <class Method> static __forceinline ListenerList::Callback3 ListenerCallback(Method method)
{
    typedef char SingleWordMethod[sizeof(Method) == sizeof(ListenerList::Callback3) ? 1 : -1];
    ListenerList::Callback3 dispatch;
    memcpy(&dispatch, &method, sizeof(dispatch));
    return dispatch;
}

// Collects matching achievement records and dispatches a revoke request.
// FUNCTION: 0x0043D650
void AchievementManagerImpl::PrimarySlot58(const void *ownerPtr, const char **names, unsigned count)
{
    const AchievementService::Owner *owner = static_cast<const AchievementService::Owner *>(ownerPtr);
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
            AchievementDefinitionEntry *entry = it->second.FindEntry(key);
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
    bool offline = true;
    if (FUN_0041E260())
        offline = FUN_0041E260()->GetConnectionState() != 5 && FUN_0041E260()->GetConnectionState() != 4;
    if (offline)
    {
        GetAchievementManager()->lastStatus = -707;
        callbacks.Notify3(ListenerCallback(&AchievementManagerListener::OnClientError), reinterpret_cast<int>(list),
                          -707, reinterpret_cast<int>(&results));
        return;
    }
    TxnPacket request;
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->UnsetAchievements(&request, owner, names, count, &client);
    typedef void (AchievementManagerImpl::*Completion)(TxnPacket *, FeslUnknown_0043AED0 *);
    Completion method = &AchievementManagerImpl::FUN_0043C940;
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    TransactorImpl *dispatcher = reinterpret_cast<TransactorImpl *>(service->vf00());
    dispatcher->SendWithCallback(&request, MemberCallback(this, method), list, 10000);
}

// Applies server changes and dispatches notifications for added and removed records.
// FUNCTION: 0x0043DA00
void AchievementManagerImpl::FUN_0043DA00(TxnPacket *input, int)
{
    if (input->HasError())
        return;
    AchievementRecordReader cursor(input);
    ChangeRecord change;
    FeslUnknown_0043AED0 added, removed;
    AchievementAwardList changed, deleted;
    AwardResults achievementResults;
    IndexedAwardResults awardResults;
    while (cursor.ReadNextChange(&change))
    {
        bool add = change.type == 1;
        bool remove = change.type == 3 || change.type == 4;
        AchievementDefinitionEntry *found = FindDefinition(groups, change.name);
        AchievementDefinitionEntry copy(*found);
        if (found)
        {
            if (found->awardIndex >= 0)
            {
                AchievementGroupEntry *group = FindGroup(found->name);
                FeslUnknown_004371B0 *award = static_cast<FeslUnknown_004371B0 *>(PrimarySlot34(group->name));
                if (add)
                {
                    int index = award->vf0C() + 1;
                    AchievementManagerImpl *manager = GetAchievementManager();
                    AchievementGroupEntry *group = manager->FindGroup(award->name);
                    if (index >= 0 && index < group->entries.end() - group->entries.begin())
                        award->index = index;
                    changed.values.push_back(*award);
                    copy.date = change.date;
                    copy.count = 1;
                    UpsertEntry(copy);
                }
                else if (remove)
                {
                    award->SetIndex(award->vf0C() - 1);
                    deleted.values.push_back(*award);
                    copy.count = 0;
                    UpsertEntry(copy);
                }
            }
            else
            {
                bool newValue = found->binary;
                FeslUnknown_00436F30 *achievement = static_cast<FeslUnknown_00436F30 *>(PrimarySlot2C(found->key));
                if (add)
                {
                    int count = newValue ? 1 : achievement->vf18() + 1;
                    added.values.push_back(*achievement);
                    copy.count = count;
                    copy.date = change.date;
                    UpsertEntry(copy);
                    achievement->count = count;
                }
                else if (remove)
                {
                    int count = achievement->vf18();
                    if (!newValue)
                    {
                        --count;
                        achievement->count = count;
                    }
                    copy.count = count;
                    UpsertEntry(copy);
                    removed.values.push_back(*achievement);
                }
            }
        }
    }
    if (static_cast<int>(added.values.size()) > 0)
    {
        FUN_0041E7B0('ACHI', 'EVNG', 0);
        AchievementManagerImpl *manager = GetAchievementManager();
        int code = manager->TranslateError(0);
        callbacks.Notify3(ListenerCallback(&AchievementManagerListener::OnAchievementListReceived),
                          reinterpret_cast<int>(&added), code, reinterpret_cast<int>(&achievementResults));
    }
    if (static_cast<int>(removed.values.size()) > 0)
    {
        FUN_0041E7B0('ACHI', 'EVNR', 0);
        AchievementManagerImpl *manager = GetAchievementManager();
        int code = manager->TranslateError(0);
        callbacks.Notify3(ListenerCallback(&AchievementManagerListener::OnClientError), reinterpret_cast<int>(&removed),
                          code, reinterpret_cast<int>(&achievementResults));
    }
    if (static_cast<int>(changed.values.size()) > 0)
    {
        FUN_0041E7B0('ACHI', 'EVNP', 0);
        AchievementManagerImpl *manager = GetAchievementManager();
        int code = manager->TranslateError(0);
        callbacks.Notify3(ListenerCallback(&AchievementManagerListener::vf30), reinterpret_cast<int>(&changed), code,
                          reinterpret_cast<int>(&awardResults));
    }
    if (static_cast<int>(deleted.values.size()) > 0)
    {
        FUN_0041E7B0('ACHI', 'EVND', 0);
        AchievementManagerImpl *manager = GetAchievementManager();
        int code = manager->TranslateError(0);
        callbacks.Notify3(ListenerCallback(&AchievementManagerListener::vf34), reinterpret_cast<int>(&deleted), code,
                          reinterpret_cast<int>(&awardResults));
    }
}

// Reconciles the returned achievement definitions and requests their counts.
// FUNCTION: 0x00441450
void AchievementManagerImpl::FUN_00441450(TxnPacket *reply, int)
{
    if (!reply->HasError())
    {
        struct DefinitionIteration
        {
            explicit __forceinline DefinitionIteration(TxnPacket *reply) : reader(reply)
            {
            }
            NextChunkReader reader;
            char field[32];
        } iter(reply);
        AchievementDefPacket result;
        while (iter.reader.ReadNextAchievementDef(&result))
        {
            bool added = false;
            AchievementDefinitionEntry record;
            AchievementGroupEntry *group = FindGroup(result.group);
            AchievementDefinitionEntry *old = group ? group->FindEntry(result.key) : 0;
            if (!old)
            {
                added = true;
                strncpy(record.name, result.group, sizeof(record.name));
                strncpy(record.key, result.key, sizeof(record.key));
            }
            else
            {
                record.AttributedRecord::operator=(*old);
                strcpy(record.key, old->key);
                record.points = old->points;
                record.awardIndex = old->awardIndex;
                record.count = old->count;
                record.date = old->date;
                record.binary = old->binary;
                _stricmp(result.group, record.name);
            }
            char value[32];
            TagFieldReader *fields = &result.fields;
            unsigned char *cursor = reinterpret_cast<unsigned char *>(fields->GetPrefix());
            while (fields->ReadNextField(&cursor, iter.field, sizeof(iter.field)))
            {
                fields->GetStringField(iter.field, reinterpret_cast<unsigned char *>(value), sizeof(value));
                record.SetAttribute(iter.field, value);
            }
            record.GetAttribute(DAT_00BF1E14, value, sizeof(value));
            eastl::string text(value);
            names.push_front(text);
            record.displayName = &names.front();
            record.awardIndex = result.id;
            if (added)
                FUN_00441330(record);
            else
                UpsertEntry(record);
        }
        int count = 0;
        const char **requestedNames = 0;
        FUN_00440600(&requestedNames, &count);
        TxnPacket request;
        AchievementService::Owner owner;
        UserManagerImpl *users = static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
        owner.id = static_cast<UserInfo *>(users->GetCurrentUser())->GetUnk88();
        owner.type = 1;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->GetOwnerAchievementsByGroup(&request, &owner, 1, requestedNames, count, 0);
        typedef void (AchievementManagerImpl::*ResponseCallback)(TxnPacket *, int);
        ResponseCallback callback = &AchievementManagerImpl::FUN_0043D0E0;
        service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        reinterpret_cast<TransactorImpl *>(service->vf00())->FUN_00433700(&request, this, callback, 0, 10000);
        Allocator::GetInstance()->vf08_Free(requestedNames, 2);
    }
    else
    {
        state = 5;
        unsigned code = reply->GetStatus();
        AchievementManagerImpl *manager = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        error = manager->TranslateError(code);
    }
}
} // namespace Fesl

// The award types instantiated above emit the base deleting destructor.
// FUNCTION: 0x00436F10 Fesl::AchievementGrantBase::`scalar deleting destructor'

// The award history and attribute record tables (inlined above) emit their deleting destructors here too.
// FUNCTION: 0x00438F80 Fesl::AchievementHistoryList::`scalar deleting destructor'
// FUNCTION: 0x0043A4C0 Fesl::AttributedRecord::`scalar deleting destructor'
// FUNCTION: 0x0043C0A0 Fesl::FeslUnknown_0043AED0::`scalar deleting destructor'
// FUNCTION: 0x0043CEF0 Fesl::AchievementGroupEntry::`scalar deleting destructor'
// FUNCTION: 0x0043C0D0 Fesl::AchievementAwardList::`scalar deleting destructor'
// FUNCTION: 0x00439480 Fesl::FeslUnknown_004371B0::FeslUnknown_004371B0

// FUNCTION: 0x004384C0 eastl::ListBase<Fesl::AchievementHistoryEntry, eastl::allocator>::DoClear
template void eastl::ListBase<Fesl::AchievementHistoryEntry, eastl::allocator>::DoClear();

const char *DAT_00BF1E14 = "display_name";
const char *DAT_00BF1088 = "gclient";

// The group definition record: an empty attribute map and name, an empty entry map.
// FUNCTION: 0x0043C330
Fesl::AchievementGroupEntry::AchievementGroupEntry()
{
    indexed = 0;
}
