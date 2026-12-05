// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include <string.h>
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/ExceptionListReader.h"
#include "ServiceHubImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/MemberCallback.h"
#include "TransactorImpl.h"
#include "Fesl/FeslUnknown_004385C0.h"

typedef Fesl::GroupMap GroupMap;

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <>
GroupMap::iterator eastl::lower_bound(GroupMap::iterator, GroupMap::iterator, const eastl::string &,
                                      GroupMap::value_compare);
template <> GroupMap::mapped_type &GroupMap::operator[](const key_type &);

static __forceinline eastl::pair<GroupMap::iterator, GroupMap::iterator> FindGroupRange(GroupMap *groups,
                                                                                        const eastl::string &key,
                                                                                        GroupMap::iterator end)
{
    // Capture the range before the out-of-line search.
    GroupMap::iterator pos = eastl::lower_bound(groups->mpBegin, end, key, groups->value_comp());
    if (pos != end && !(key < pos->first))
        return eastl::pair<GroupMap::iterator, GroupMap::iterator>(pos, pos + 1);
    return eastl::pair<GroupMap::iterator, GroupMap::iterator>(end, end);
}

static __forceinline void ApplyGroupEntry(Fesl::AchievementManagerImpl *manager,
                                          const Fesl::AchievementDefinitionEntry &entry,
                                          const eastl::allocator &allocator)
{
    Fesl::AchievementManagerImpl *self = manager;
    const char *name = entry.name;
    eastl::string key(name, allocator);
    GroupMap *map = &manager->groups;
    GroupMap::iterator end = map->end();
    eastl::pair<GroupMap::iterator, GroupMap::iterator> range = FindGroupRange(map, key, end);
    GroupMap::iterator pos = range.first != range.second ? range.first : end;
    Fesl::AchievementGroupEntry *group;
    if (pos == self->groups.end())
    {
        group = &(*map)[key];
        char *destination = group->name;
        if (!name)
            *destination = 0;
        else
            strncpy(destination, name, sizeof(group->name));
    }
    else
        group = &pos->second;
    group->indexed = entry.awardIndex >= 0;
    group->InsertEntry(entry);
}

int FUN_0041E7B0(int type, int key, const char *text);

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::Map ErrorMap;
typedef ErrorMap::base_type::base_type ErrorTree;

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::Map ErrorMap;
typedef ErrorMap::base_type ErrorMapBase;
typedef ErrorMapBase::base_type ErrorTree;

template <>
ErrorTree::iterator ErrorTree::DoInsertValue(ErrorTree::iterator position, const ErrorTree::value_type &value,
                                             eastl::true_type);

static __forceinline ErrorMapBase *InitMapped(ErrorMapBase *self, int *v)
{
    *v = 0;
    return self;
}

namespace Fesl
{
static __forceinline AchievementManagerImpl *GetAchievementManager()
{
    return static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
}

// Whether the connection manager reports state 5 or 4 (asked anew each time).
static __forceinline bool IsOnline()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4);
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00437630_FUN_00437630.cpp
// FUNCTION: 0x00437630
int Fesl::AchievementManagerImpl::PrimarySlot20() const
{
    int size = unk44 * 0x60;
    if (size != 0)
        return size + 0x80;
    return 0;
}

// From src/ThirdParty_Fesl/0x00437650_FUN_00437650.cpp
// FUNCTION: 0x00437650
int Fesl::AchievementManagerImpl::TranslateError(int code)
{
    int result;
    switch (code)
    {
    case 0:
        result = 0;
        break;
    case -102:
        result = -102;
        break;
    case -109:
    case -105:
    case -104:
    case -103:
    case -100:
    case 20:
        result = -702;
        break;
    case 99:
        result = -701;
        break;
    case 19052:
        result = -722;
        break;
    case 19042:
        result = -709;
        break;
    case 19001:
        result = -721;
        break;
    case 19020:
    case 19021:
    case 19023:
        result = -717;
        break;
    default:
        result = code;
        break;
    }
    lastStatus = code;
    return result;
}

// From src/ThirdParty_Fesl/0x00437910_FUN_00437910.cpp
// FUNCTION: 0x00437910
void Fesl::AchievementManagerImpl::PrimarySlot64(const AchievementService::Owner *owner, const char **names,
                                                 unsigned count)
{
    PrimarySlot60(owner, names, count);
}

// From src/ThirdParty_Fesl/0x00437C20_FUN_00437C20.cpp
// Clears entry fields in each group unless the state is 3.
// FUNCTION: 0x00437C20
void Fesl::AchievementManagerImpl::FUN_00437C20(int unused)
{
    if (state != 3)
    {
        GroupMap::iterator group = groups.begin();
        GroupMap::iterator end = groups.end();
        GroupMap::iterator cursor = group;
        for (; group != end; ++group, ++cursor)
        {
            eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator entry =
                cursor->second.entries.begin();
            eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator endEntry =
                cursor->second.entries.end();
            eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator cursorEntry = entry;
            for (; entry != endEntry; ++entry, ++cursorEntry)
            {
                cursorEntry->second.awardIndex = -1;
                cursorEntry->second.count = 0;
            }
        }
    }
}

// FUNCTION: 0x00438420 QueueMemberError
template void TransactorImpl::QueueMemberError<Fesl::AchievementGrant>(
    int, Fesl::AchievementGrant *, void (Fesl::AchievementGrant::*)(Fesl::TxnPacket *, int), unsigned);

// FUNCTION: 0x00438470 SendToMember
template void TransactorImpl::SendToMember<Fesl::AchievementGrant>(Fesl::TxnPacket *, Fesl::AchievementGrant *,
                                                                   void (Fesl::AchievementGrant::*)(Fesl::TxnPacket *,
                                                                                                    int),
                                                                   void *, unsigned);

// From src/ThirdParty_Fesl/0x00439520_FUN_00439520.cpp
// Inserts a node into the tree, taking storage from its free list when
// available.
// FUNCTION: 0x00439520 eastl::rbtree<Fesl::AchievementGrant *,eastl::pair<Fesl::AchievementGrant * const,int>,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator>,eastl::use_first<eastl::pair<Fesl::AchievementGrant * const,int> >,1,1>::DoInsertValueImpl
template ErrorTree::iterator ErrorTree::DoInsertValueImpl(ErrorTree::node_type *pNodeParent,
                                                          const ErrorTree::value_type &value, bool bForceToLeft);

namespace Fesl
{

// The definition record's implicit destructor: vf30 calls its out-of-line copy on its early returns.
// FUNCTION: 0x00439BC0 Fesl::AchievementDefinitionEntry::~AchievementDefinitionEntry

// The award definition's attribute (looked up by group and name).
// FUNCTION: 0x0043A050
bool AchievementGrant::vf0C(char *attribute, char *out, unsigned size)
{
    AchievementGroupEntry *group = GetAchievementManager()->FindGroup(key);
    if (group)
    {
        AchievementDefinitionEntry *definition = group->FindEntry(name);
        if (definition)
            return definition->GetAttribute(attribute, out, size);
    }
    return false;
}

// FUNCTION: 0x0043A090
bool AchievementGrant::vf14()
{
    AchievementGroupEntry *group = GetAchievementManager()->FindGroup(key);
    if (group)
    {
        AchievementDefinitionEntry *definition = group->FindEntry(name);
        if (definition)
            return definition->binary;
    }
    return false;
}

// Online: the definition's date for an offline-granted award, else the award's own.
// FUNCTION: 0x0043A140
const FeslDateTime *AchievementGrant::GetDate()
{
    if (!IsOnline())
        return 0;
    if (IsOffline())
    {
        AchievementGroupEntry *group = GetAchievementManager()->FindGroup(key);
        if (!group)
            return 0;
        AchievementDefinitionEntry *definition = group->FindEntry(name);
        if (!definition)
            return 0;
        return &definition->date;
    }
    return &date;
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x0043BF50_FUN_0043BF50.cpp
// Finds or inserts the value associated with a key.
// FUNCTION: 0x0043BF50 eastl::map<Fesl::AchievementGrant *,int,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator> >::operator[]
template <> int &ErrorMapBase::operator[](Fesl::AchievementGrant *const &key)
{
    ErrorTree::iterator itLower(lower_bound(key));
    if (itLower == end() || mCompare(key, (*itLower).first))
    {
        eastl::pair<Fesl::AchievementGrant *, int> value;
        value.first = key;
        ErrorTree::iterator out =
            InitMapped(this, &value.second)
                ->DoInsertValue(itLower, *reinterpret_cast<const ErrorTree::value_type *>(&value), eastl::true_type());
        itLower.mpNode = out.mpNode;
    }
    return (*itLower).second;
}

namespace Fesl
{

// FUNCTION: 0x0043E0C0
int AchievementGrant::FUN_0043E0C0(AchievementDefinitionEntry *definition)
{
    if (definition->binary)
    {
        if (!definition->count)
        {
            definition->count = 1;
            GetAchievementManager()->UpsertEntry(*definition);
            return 0;
        }
        return -712;
    }
    return -710;
}

// Updates the granted achievement's count and date, then notifies listeners.
// FUNCTION: 0x0043E110
void AchievementGrant::FUN_0043E110(TxnPacket *input, int)
{
    int result;
    int status = input->GetStatus();
    ExceptionListReader exceptions;
    exceptions.index = 0;
    exceptions.owner = input;
    char nameBuffer[32];
    while (!status && exceptions.ReadNext(nameBuffer, sizeof(nameBuffer), &status))
    {
    }
    if (!status)
    {
        AchievementManagerImpl *manager = GetAchievementManager();
        AchievementGroupEntry *group = manager->FindGroup(key);
        const AttributedRecord *entry = group;
        if (group)
            entry = group->FindEntry(name);

        AchievementDefinitionEntry record(static_cast<const AchievementDefinitionEntry &>(*entry));
        if (!record.binary && IsOffline())
        {
            ++record.count;
            GetAchievementManager()->UpsertEntry(record);
        }
        AchievementRecordReader iterator(input);
        AchievementRecord achievement;
        if (iterator.ReadNextAchievement(&achievement))
        {
            record.date = achievement.date;
            date = achievement.date;
            ServiceHubImpl *service = DAT_00C1D9E4;
            static_cast<AchievementManagerImpl *>(service->GetManager0())->UpsertEntry(record);
        }
        FUN_0041E7B0('ACHI', 'EVNG', 0);
        AchievementManagerImpl *object = GetAchievementManager();
        result = object->TranslateError(0);
        AchievementManagerImpl *notify = GetAchievementManager();
        notify->callbacks.Notify2(&AchievementManagerListener::OnAwardGranted, static_cast<void *>(this), result);
    }
    else
    {
        if (input->GetStatus() == 0x4a4c)
        {
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->TranslateError(-710);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(&AchievementManagerListener::OnAwardGranted, static_cast<void *>(this), result);
        }
        else
        {
            int error = status;
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->TranslateError(error);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(&AchievementManagerListener::OnAwardGranted, static_cast<void *>(this), result);
        }
    }
}

// Updates the removed achievement's count, then notifies listeners.
// FUNCTION: 0x0043E340
void AchievementGrant::FUN_0043E340(TxnPacket *input, int)
{
    int result;
    int status = input->GetStatus();
    ExceptionListReader exceptions;
    exceptions.index = 0;
    exceptions.owner = input;
    char nameBuffer[32];
    while (!status && exceptions.ReadNext(nameBuffer, sizeof(nameBuffer), &status))
    {
    }
    if (!status)
    {
        AchievementManagerImpl *manager = GetAchievementManager();
        AchievementGroupEntry *group = manager->FindGroup(key);
        const AttributedRecord *entry = group;
        if (group)
            entry = group->FindEntry(name);

        AchievementDefinitionEntry record(static_cast<const AchievementDefinitionEntry &>(*entry));
        if (IsOffline())
        {
            if (record.count > 0)
                --record.count;
            GetAchievementManager()->UpsertEntry(record);
        }
        FUN_0041E7B0('ACHI', 'EVNR', 0);
        AchievementManagerImpl *object = GetAchievementManager();
        result = object->TranslateError(0);
        AchievementManagerImpl *notify = GetAchievementManager();
        notify->callbacks.Notify2(&AchievementManagerListener::OnAwardRemoved, static_cast<void *>(this), result);
    }
    else
    {
        if (input->GetStatus() == 0x4a4d)
        {
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->TranslateError(-711);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(&AchievementManagerListener::OnAwardRemoved, static_cast<void *>(this), result);
        }
        else
        {
            int error = status;
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->TranslateError(error);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(&AchievementManagerListener::OnAwardRemoved, static_cast<void *>(this), result);
        }
    }
}

// Grants the award: online by a request (offline-granted awards first through FUN_0043E0C0), offline through the
// definition; the listeners hear OnAwardGranted on failure.
// FUNCTION: 0x0043F2E0
void AchievementGrant::vf30()
{
    AchievementGroupEntry *group = GetAchievementManager()->FindGroup(key);
    const AttributedRecord *entry = group;
    if (group)
        entry = group->FindEntry(name);
    AchievementDefinitionEntry definition(static_cast<const AchievementDefinitionEntry &>(*entry));
    if (IsOnline())
    {
        if (IsOffline() && definition.binary)
        {
            int error = FUN_0043E0C0(&definition);
            if (error)
            {
                TransactorImpl *transactor = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
                transactor->QueueMemberError(GetAchievementManager()->TranslateError(error), this,
                                             &AchievementGrant::FUN_0043E110, 0);
                return;
            }
        }
        char buffer[0x100];
        TxnPacket request(buffer, 0x100);
        const char *names = name;
        AchievementManagerImpl *manager = GetAchievementManager();
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->SetAchievements(&request, &owner, &names, 1, manager->GetClient());
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->vf00()
            ->SendToMember(&request, this, &AchievementGrant::FUN_0043E110, 0, 10000);
    }
    else if (definition.binary)
    {
        int error = FUN_0043E0C0(&definition);
        if (error || definition.points == -1)
        {
            int result = GetAchievementManager()->TranslateError(error);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(&AchievementManagerListener::OnAwardGranted, static_cast<void *>(this), result);
            return;
        }
    }
    else
    {
        int result = GetAchievementManager()->TranslateError(-707);
        AchievementManagerImpl *notify = GetAchievementManager();
        notify->callbacks.Notify2(&AchievementManagerListener::OnAwardGranted, static_cast<void *>(this), result);
    }
}

// Removes the award (online only; the listeners hear OnAwardRemoved offline).
// FUNCTION: 0x0043F5A0
void AchievementGrant::vf34()
{
    if (!IsOnline())
    {
        int result = GetAchievementManager()->TranslateError(-707);
        AchievementManagerImpl *notify = GetAchievementManager();
        notify->callbacks.Notify2(&AchievementManagerListener::OnAwardRemoved, static_cast<void *>(this), result);
        return;
    }
    if (!HasDate())
    {
        TransactorImpl *transactor = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
        transactor->QueueMemberError(GetAchievementManager()->TranslateError(-717), this,
                                     &AchievementGrant::FUN_0043E340, 0);
        return;
    }
    char buffer[0x100];
    TxnPacket request(buffer, 0x100);
    const char *names = name;
    AchievementManagerImpl *manager = GetAchievementManager();
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->UnsetAchievements(&request, &owner, &names, 1, manager->GetClient());
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->vf00()
        ->SendToMember(&request, this, &AchievementGrant::FUN_0043E340, 0, 10000);
}
} // namespace Fesl

// Finds or inserts the achievement group and applies the entry to it.
// FUNCTION: 0x00441330
void Fesl::AchievementManagerImpl::FUN_00441330(const AchievementDefinitionEntry &entry)
{
    ApplyGroupEntry(this, entry, eastl::allocator("EASTL basic_string"));
}

// Folded virtual methods on Fesl::AchievementManagerImpl.
int Fesl::AchievementManagerImpl::GetStatus() const
{
    return lastStatus;
}

void *Fesl::AchievementManagerImpl::PrimarySlot40()
{
    return &ownedGrants;
}

void *Fesl::AchievementManagerImpl::PrimarySlot4C()
{
    return &ownedAwards;
}

void Fesl::AchievementManagerImpl::Idle(int)
{
}

void Fesl::AchievementManagerImpl::vf08(int)
{
}

void Fesl::AchievementManagerImpl::vf0C()
{
}

void Fesl::AchievementManagerImpl::vf14()
{
}

void Fesl::AchievementManagerImpl::vf1C()
{
}

void Fesl::AchievementManagerImpl::vf20(unsigned)
{
}

int Fesl::AchievementManagerImpl::vf24()
{
    return state;
}

int Fesl::AchievementManagerImpl::vf28()
{
    return 0;
}

int Fesl::AchievementManagerImpl::vf2C()
{
    return error;
}

int Fesl::AchievementManagerImpl::vf30()
{
    return 0;
}
