// The original translation unit of the object 0x00436E80..0x00442230 (Fesl achievement manager), functions in exe
// order (dev/translation-units.md section 6: one of the library's own objects, after the TagArchive object).

// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <EASTL/list.h>
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"

template <> inline eastl::ListBase<Fesl::AchievementGrant, eastl::allocator>::~ListBase()
{
    DoClear();
}
template <> inline eastl::ListBase<Fesl::AchievementAward, eastl::allocator>::~ListBase()
{
    DoClear();
}

#include "Fesl/FeslUnknown_00437050.h"

template <> inline eastl::ListBase<Fesl::AchievementGroup, eastl::allocator>::~ListBase()
{
    DoClear();
}

#include "Fesl/AchievementManagerImpl.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include "Fesl/AchievementGroupDefinition.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/ExceptionListReader.h"
#include "ServiceHubImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/UserManagerImpl.h"
#include "TransactorImpl.h"
#include "Fesl/FeslUnknown_004385C0.h"
#include <EASTL/vector.h>
#include <EASTL/vector_map.h>

// The library's string and container helpers, defined once in AchievementContainerOps.cpp and HandlerMap.cpp.
template <> bool eastl::operator<(const eastl::string &a, const eastl::string &b);

template <>
Fesl::GroupMap::iterator eastl::lower_bound(Fesl::GroupMap::iterator, Fesl::GroupMap::iterator, const eastl::string &,
                                            Fesl::GroupMap::value_compare);

template <>
eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::base_type::iterator eastl::lower_bound(
    eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::base_type::iterator,
    eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::base_type::iterator, const eastl::string &,
    eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::value_compare);

template <>
eastl::vector_map<eastl::string, eastl::string>::base_type::iterator eastl::lower_bound(
    eastl::vector_map<eastl::string, eastl::string>::base_type::iterator,
    eastl::vector_map<eastl::string, eastl::string>::base_type::iterator, const eastl::string &,
    eastl::vector_map<eastl::string, eastl::string>::value_compare);

template <>
template <>
eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> *eastl::copy_impl<
    false,
    EASTL_ITC_NS::random_access_iterator_tag>::do_copy(eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> *,
                                                       eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> *,
                                                       eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> *);

template <>
template <>
Fesl::GroupMap::base_type::value_type *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(
    Fesl::GroupMap::base_type::value_type *, Fesl::GroupMap::base_type::value_type *,
    Fesl::GroupMap::base_type::value_type *);

template <>
template <>
eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> *eastl::copy_backward_impl<
    false,
    EASTL_ITC_NS::random_access_iterator_tag>::do_copy(eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> *,
                                                       eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> *,
                                                       eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> *);

template <> eastl::string &eastl::string::assign(const char *, const char *);

typedef Fesl::GroupMap GroupMap;

template <> GroupMap::insert_return_type GroupMap::insert(const value_type &);

template <> GroupMap::iterator GroupMap::insert(const_iterator, const value_type &);

template <> GroupMap::mapped_type &GroupMap::operator[](const key_type &);

template <> inline Fesl::GroupMap::iterator Fesl::GroupMap::find(const eastl::string &key)
{
    const iterator last = mpEnd;
    const iterator lower = eastl::lower_bound(mpBegin, last, key, mValueCompare);
    iterator upper(lower);
    if (lower != last && !mValueCompare(key, *lower))
        ++upper;
    return lower != upper ? lower : last;
}

int FUN_0041E7B0(int type, int key, const char *text);

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::Map ErrorMap;

typedef ErrorMap::base_type::base_type ErrorTree;

typedef ErrorMap::base_type ErrorMapBase;

typedef ErrorMapBase::base_type ErrorTree;

typedef eastl::vector<eastl::string> StringVector;

template <> void StringVector::DoDestroyValues(StringVector::pointer, StringVector::pointer);

// The library's string append (0x00425AB0) is the core object's.
template <> eastl::string &eastl::string::append(const char *, const char *);

typedef Fesl::GroupMap::base_type GroupVector;

typedef GroupVector::value_type GroupPair;

template <> inline GroupPair *eastl::copy_backward(GroupPair *first, GroupPair *last, GroupPair *result)
{
    return eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(first, last, result);
}

#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "Fesl/ListenerList.h"
#include <EASTL/sort.h>

typedef eastl::list<Fesl::AchievementHistoryEntry> HistoryEntryList;

typedef eastl::list<Fesl::AwardHistoryRecord> AwardHistoryRecordList;

typedef eastl::list<Fesl::AchievementGrant> GrantList;

typedef eastl::list<Fesl::AchievementAward> AwardEntryList;

typedef eastl::list<Fesl::AchievementGroup> GroupList;

template <> inline HistoryEntryList::base_type::node_type *HistoryEntryList::base_type::DoAllocateNode()
{
    return (node_type *)mAllocator.allocate(sizeof(node_type));
}
template <> inline void HistoryEntryList::base_type::DoFreeNode(HistoryEntryList::base_type::node_type *p)
{
    mAllocator.deallocate(p, sizeof(node_type));
}

template <> inline AwardHistoryRecordList::base_type::node_type *AwardHistoryRecordList::base_type::DoAllocateNode()
{
    return (node_type *)mAllocator.allocate(sizeof(node_type));
}
template <> inline void AwardHistoryRecordList::base_type::DoFreeNode(AwardHistoryRecordList::base_type::node_type *p)
{
    mAllocator.deallocate(p, sizeof(node_type));
}

typedef bool(__cdecl *HistoryOrder)(Fesl::AchievementHistoryEntry, Fesl::AchievementHistoryEntry);

typedef bool(__cdecl *RecordOrder)(Fesl::AwardHistoryRecord, Fesl::AwardHistoryRecord);

typedef bool(__cdecl *GrantOrder)(Fesl::AchievementGrant, Fesl::AchievementGrant);

typedef bool(__cdecl *GroupOrder)(Fesl::AchievementGroup, Fesl::AchievementGroup);

int FUN_004372D0(const Fesl::AchievementGrant *, const Fesl::AchievementGrant *);

int FUN_004373A0(const Fesl::AchievementAward *, const Fesl::AchievementAward *);

int FUN_00437500(const Fesl::AchievementHistoryEntry *, const Fesl::AchievementHistoryEntry *);

namespace Fesl
{
bool __cdecl FUN_00437BB0(AchievementHistoryEntry a, AchievementHistoryEntry b);

bool __cdecl FUN_00437BD0(AwardHistoryRecord a, AwardHistoryRecord b);

bool __cdecl FUN_004395A0(AchievementGrant a, AchievementGrant b);

bool __cdecl FUN_004395E0(AchievementAward a, AchievementAward b);

AchievementGrantList::Compare PTR_FUN_00BF1E00 = ::FUN_004372D0;

int(__cdecl *PTR_FUN_00BF1E0C)(const AchievementHistoryEntry *, const AchievementHistoryEntry *) = ::FUN_00437500;

AwardHistoryList::Compare DAT_00BF1E10 = reinterpret_cast<AwardHistoryList::Compare>(::FUN_00437500);

} // namespace Fesl
extern int(__cdecl *DAT_00BF1E08)(const Fesl::AchievementAward *, const Fesl::AchievementAward *);

Fesl::AchievementGroupList::Compare DAT_00BF1E04 = reinterpret_cast<Fesl::AchievementGroupList::Compare>(FUN_004373A0);

bool FUN_0043CD40(Fesl::AchievementGroup, Fesl::AchievementGroup) throw();

static __forceinline bool IsUserId(__int64 id, const Fesl::UserInfo *user)
{
    return id == user->GetUnk88();
}

static __forceinline bool MatchesCurrentOwner(Fesl::AchievementAward *self)
{
    Fesl::UserManagerImpl *users = static_cast<Fesl::UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
    Fesl::UserInfo *obj = static_cast<Fesl::UserInfo *>(users->GetCurrentUser());
    __int64 value = self->owner.id;
    return value == obj->GetUnk88();
}

static __forceinline void copyText(char *dst, const char *src)
{
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 32);
}

struct AwardOwnerFields
{
    int a, b, c, d;
};

struct AwardRecordSource
{
    int a, b, c, d;
    char first[32];
    char second[32];
    Fesl::FeslDateTime date;
    int reserved[3];
    int awardCount;
};

class AwardHistoryEntry
{
    int a, b, c, d;
    Fesl::FeslDateTime date;
    int count;
    char second[32], first[32];

  public:
    AwardHistoryEntry(const AwardRecordSource &source);
};

class FeslObjectImpl
{
    char pad[0x80];
    eastl::list<Fesl::AwardHistoryRecord> list;

  public:
    void FUN_00438C30(Fesl::TxnPacket *, int);
};

static __forceinline TransactorImpl *Transactions()
{
    Fesl::AchievementService *service = static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? service->vf00() : 0;
}

typedef void (Fesl::AchievementGrant::*AwardCompletion)(Fesl::TxnPacket *, int);

typedef bool (ErrorQueue::*QueueCallback)(int code, Fesl::MemberCallback callback, unsigned context);

typedef void (Fesl::AchievementGroup::*GroupCompletion)(Fesl::TxnPacket *, int);

#include "Fesl/FeslUnknown_00421FB0.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/ChangeRecord.h"
#include "Fesl/FeslUnknown_00426370.h"

const char *DAT_00BF1E14 = "display_name";

const char *DAT_00BF1088 = "gclient";

typedef eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry> DefinitionPair;

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant> AwardResults;

typedef AwardResults::Map ErrorMap;

template <> inline ErrorMap::fixed_map() : base_type(fixed_allocator_type(mBuffer))
{
}

typedef Fesl::AwardResultMapImpl<Fesl::AchievementAward> IndexedAwardResults;

typedef IndexedAwardResults::Map IndexedAwardErrorMap;

typedef IndexedAwardErrorMap::base_type::base_type IndexedAwardErrorTree;

namespace Fesl
{
__forceinline AttributedRecord::AttributedRecord()
{
    *name = 0;
    displayName = 0;
}

__forceinline AchievementAward::AchievementAward()
{
    name[0] = 0;
    text24[0] = 0;
    text44[0] = 0;
    index = -1;
}

// Applies a pending achievement response and notifies listeners.

static __forceinline AchievementManagerImpl *GetAchievementManager()
{
    return static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
}

static __forceinline void SetAwardIndex(AchievementAward &award, int i)
{
    AchievementGroupEntry *group = GetAchievementManager()->FindGroup(award.name);
    if (i >= 0 && i < group->entries.end() - group->entries.begin())
        award.index = i;
}

} // namespace Fesl
// The award types instantiated above emit the base deleting destructor.

#include "Fesl/FeslUnknown_00429F00.h"

typedef Fesl::AchievementAward Award;

typedef eastl::list<Award>::iterator AwardIterator;

typedef bool(__cdecl *AwardOrder)(Award, Award);

#include "Fesl/AchievementDefinition.h"
#include "Fesl/FeslUnknown_00439950.h"
#include "Fesl/FeslUnknown_0043C3A0.h"
#include <EASTL/algorithm.h>
#include <EASTL/memory.h>
#include <EASTL/string.h>

typedef eastl::vector_map<eastl::string, eastl::string> AttributeMap;

typedef AttributeMap::base_type AttributeVector;

typedef AttributeVector::value_type AttributePair;

typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry> DefinitionMap;

typedef DefinitionMap::base_type EntryVector;

typedef EntryVector::value_type EntryPair;

template <> AttributeMap::insert_return_type AttributeMap::insert(const AttributePair &);

template <> inline AttributeMap::iterator AttributeMap::find(const eastl::string &key)
{
    const iterator last = mpEnd;
    const iterator lower = eastl::lower_bound(mpBegin, last, key, mValueCompare);
    iterator upper(lower);
    if (lower != last && !mValueCompare(key, *lower))
        ++upper;
    return lower != upper ? lower : last;
}

template <> inline DefinitionMap::iterator DefinitionMap::find(const eastl::string &key)
{
    const iterator last = mpEnd;
    const iterator lower = eastl::lower_bound(mpBegin, last, key, mValueCompare);
    iterator upper(lower);
    if (lower != last && !mValueCompare(key, *lower))
        ++upper;
    return lower != upper ? lower : last;
}

static __forceinline void copyAwardString(char *dst, const char *src)
{
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 32);
}

struct FeslData
{
    char pad0[0x18];
    char firstText[0x24];
    char secondText[0x28];
    int numericValue;
    char pad68[0xc];
    bool hasValue;
    void SetField(int, char *);
};

struct FeslRecord
{
    eastl::string key;
    Fesl::AchievementDefinitionEntry value;
    void FUN_0043A510();
};

static __forceinline void AssignText(char (&text)[32], const char *source)
{
    if (!source)
        text[0] = 0;
    else
        strncpy(text, source, sizeof(text));
}

#include <intrin.h>
#include "Fesl/Collection.h"
#include "Fesl/FeslUnknown_00438300.h"
#include "Fesl/FeslUnknown_004384C0.h"

int FUN_004373A0(const Fesl::AchievementAward *left, const Fesl::AchievementAward *right);

// The record list's sort comparator (installed by Sort, reset to FUN_004373A0 after).
Fesl::AchievementAwardList::Compare DAT_00BF1E08 = FUN_004373A0;

#include "Fesl/ContainerAllocator.h"
#include <EASTL/allocator.h>

typedef eastl::list<Fesl::AchievementHistoryEntry> HistoryList;

namespace Fesl
{
__forceinline AchievementGrant::AchievementGrant()
{
    key[0] = 0;
    name[0] = 0;
    count = 0;
}

static __forceinline void AppendGroupEntries(GroupMap::iterator group,
                                             eastl::vector_map<eastl::string, AchievementDefinitionEntry> *,
                                             eastl::list<AchievementGrant> &out)
{
    for (eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator entry = group->second.entries.begin();
         entry != group->second.entries.end();)
    {
        AchievementGrant data;
        if (!entry->second.name)
            data.key[0] = 0;
        else
            strncpy(data.key, entry->second.name, 32);
        if (!entry->second.key)
            data.name[0] = 0;
        else
            strncpy(data.name, entry->second.key, 32);
        data.count = entry->second.count;
        if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
        {
            UserManagerImpl *users = static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
            data.owner = AchievementService::Owner(static_cast<UserInfo *>(users->GetCurrentUser())->GetUnk88());
        }
        if (&entry->second.date)
            data.date = entry->second.date;
        out.push_back(data);
        ++entry;
    }
}

} // namespace Fesl
int FUN_0041E7B0(int, int, const char *);

struct AchievementManagerCallbacks : Fesl::AchievementManagerImpl
{
    void FUN_0043BBD0(Fesl::TxnPacket *owner, int unused);
};

namespace Fesl
{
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

} // namespace Fesl
#include <EASTL/utility.h>
#include <iosfwd>

typedef eastl::list<Fesl::AwardHistoryRecord> RecordList;

typedef eastl::list<Fesl::AchievementGrant> AwardList;

typedef eastl::generic_iterator<eastl::string *, void> StringIterator;

typedef AttributeVector::value_type Attribute;

typedef AttributeVector::iterator AttributeIterator;

typedef eastl::generic_iterator<Attribute *, void> AttributeCursor;

typedef DefinitionMap::base_type DefinitionVector;

typedef DefinitionVector::value_type DefinitionPair;

typedef DefinitionVector::iterator DefinitionIterator;

typedef eastl::generic_iterator<DefinitionPair *, void> DefIterator;

typedef Fesl::GroupMap::iterator GroupIterator;

typedef Fesl::GroupMap::value_compare GroupCompare;

#include <stdlib.h>

template <> eastl::pair<DefinitionMap::iterator, bool> DefinitionMap::insert(const DefinitionMap::value_type &);

// FUNCTION: 0x00436E80
bool FUN_00436E80()
{
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4)
            return true;
    }
    return false;
}

// FUNCTION: 0x00436EC0
void Fesl::AchievementGrant::SetOwner(const AchievementService::Owner *src)
{
    if (src != 0)
    {
        owner = *src;
    }
}

namespace Fesl
{
// FUNCTION: 0x00436F10 Fesl::AchievementGrantBase::`scalar deleting destructor'

} // namespace Fesl
// FUNCTION: 0x00436F30
bool Fesl::AchievementGrant::IsOffline()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4) &&
           IsUserId(owner.id, static_cast<UserInfo *>(
                                  static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5())->GetCurrentUser()));
}

// FUNCTION: 0x00436FA0
void Fesl::AchievementGrant::vf38()
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        char buffer[256];
        TxnPacket request(buffer, 256);
        const char *p = name;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->EvalAchievements(&request, &owner, &p, 1);
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->vf00()->Send(&request);
    }
}

namespace Fesl
{
// Asks the achievement service for this group's awards of the local user while connected.
// FUNCTION: 0x00437050
void AchievementGroup::vf14()
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        char buffer[256];
        TxnPacket request(buffer, sizeof(buffer));
        const char *group = name;
        AchievementService::Owner owner;
        owner.id = static_cast<UserInfo *>(static_cast<UserManager *>(DAT_00C1D9E4->GetManager5())->GetCurrentUser())
                       ->GetUnk88();
        owner.type = 1;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->EvalAchievementsByGroup(&request, &owner, &group, 1);
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->vf00()->Send(&request);
    }
}

} // namespace Fesl
// FUNCTION: 0x00437150
void Fesl::AchievementGroup::vf1C()
{
    for (int i = 0; i < (int)awards.Count(); ++i)
        awards.At(i)->vf2C();
}

// FUNCTION: 0x00437190 Fesl::AchievementAwardBase::`scalar deleting destructor'

// FUNCTION: 0x004371B0
bool Fesl::AchievementAward::FUN_004371B0()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4) &&
           MatchesCurrentOwner(this);
}

// FUNCTION: 0x00437220
void Fesl::AchievementAward::vf20()
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        char buffer[256];
        TxnPacket request(buffer, 256);
        const char *names = name;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->EvalAchievementsByGroup(&request, &owner, &names, 1);
        service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->vf00()->Send(&request);
    }
}

// Sorts dated entries first, then compares by date or by case-insensitive text.
// FUNCTION: 0x004372D0
int FUN_004372D0(const Fesl::AchievementGrant *left, const Fesl::AchievementGrant *right)
{
    Fesl::AchievementGrantBase *lhs = const_cast<Fesl::AchievementGrant *>(left);
    Fesl::AchievementGrantBase *rhs = const_cast<Fesl::AchievementGrant *>(right);
    if (lhs->HasDate() && !rhs->HasDate())
        return -1;
    if (!lhs->HasDate() && rhs->HasDate())
        return 1;
    if (lhs->HasDate() && rhs->HasDate())
    {
        if (*lhs->GetDate() < *rhs->GetDate())
            return -1;
        return !(*lhs->GetDate() == *rhs->GetDate());
    }
    return _stricmp(lhs->GetName(), rhs->GetName());
}

// FUNCTION: 0x004373A0
int FUN_004373A0(const Fesl::AchievementAward *left, const Fesl::AchievementAward *right)
{
    return _stricmp(left->GetName(), right->GetName());
}

// FUNCTION: 0x004373D0
Fesl::AchievementHistoryEntry::AchievementHistoryEntry(const AchievementHistoryPacket *record)
{
    owner = *reinterpret_cast<const AchievementService::Owner *>(&record->ownerIdLow);
    copyText(group, record->text10);
    from = record->date50;
    copyText(name, record->text30);
    count = record->count;
    to = record->date5C;
}

// FUNCTION: 0x00437470
AwardHistoryEntry::AwardHistoryEntry(const AwardRecordSource &source) : a(0), b(0), c(0)
{
    *(AwardOwnerFields *)&a = *(const AwardOwnerFields *)&source.a;
    date = source.date;
    count = source.awardCount;
    copyText(second, source.second);
    copyText(first, source.first);
}

// FUNCTION: 0x00437500
int FUN_00437500(const Fesl::AchievementHistoryEntry *second, const Fesl::AchievementHistoryEntry *first)
{
    const Fesl::FeslDateTime &a = first->from;
    const Fesl::FeslDateTime &b = second->from;
    if (b < a)
        return -1;
    return !(b == a);
}

// FUNCTION: 0x00437540
void Fesl::AchievementDefinition::SetName(const char *source)
{
    if (source == 0)
    {
        name[0] = 0;
        return;
    }
    strncpy(name, source, sizeof(name));
}

// FUNCTION: 0x00437560
void Fesl::AchievementDefinition::SetDescription(const char *s)
{
    copyAwardString(description, s);
}

// FUNCTION: 0x00437580
void FeslData::SetField(int type, char *value)
{
    if (type == 2 || type == 3)
    {
        char *p = strstr(value, ";");
        *p = 0;
        sscanf(value, "%32s", secondText);
        char *q = strstr(p + 1, ";");
        *q = 0;
        sscanf(p + 1, "%32s", firstText);
        sscanf(q + 1, "%d", &numericValue);
        hasValue = true;
    }
}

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

namespace Fesl
{
// Sends a constructed request through the Fesl service when its state permits.
// From src/ThirdParty_Fesl/0x004377D0_FUN_004377D0.cpp
// FUNCTION: 0x004377D0
void AchievementManagerImpl::PrimarySlot5C(const AchievementService::Owner *owner, const char **names, unsigned count)
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        TxnPacket packet;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->EvalAchievements(&packet, owner, names, count);
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00()->Send(&packet);
    }
}

} // namespace Fesl
// FUNCTION: 0x00437870
void Fesl::AchievementManagerImpl::PrimarySlot60(const AchievementService::Owner *owner, const char **names,
                                                 unsigned count)
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        TxnPacket request;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->EvalAchievementsByGroup(&request, owner, names, count);
        service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->vf00()->Send(&request);
    }
}

// From src/ThirdParty_Fesl/0x00437910_FUN_00437910.cpp
// FUNCTION: 0x00437910
void Fesl::AchievementManagerImpl::PrimarySlot64(const AchievementService::Owner *owner, const char **names,
                                                 unsigned count)
{
    PrimarySlot60(owner, names, count);
}

// FUNCTION: 0x00437920
Fesl::AchievementHistoryEntry::AchievementHistoryEntry(const AchievementHistoryEntry &other)
    : owner(other.owner), from(other.from), to(other.to), count(other.count)
{
    memcpy(name, other.name, 32);
    memcpy(group, other.group, 32);
}

// FUNCTION: 0x004379D0
Fesl::AchievementHistoryEntry &Fesl::AchievementHistoryEntry::operator=(const AchievementHistoryEntry &other)
{
    AchievementHistoryEntry *self = this;
    owner = other.owner;
    from = other.from;
    to = other.to;
    count = other.count;
    for (int i = 0; i != 32; ++i)
        name[i] = other.name[i];
    for (int j = 0; j != 32; ++j)
        group[j] = other.group[j];
    return *self;
}

// FUNCTION: 0x00437A50
Fesl::AwardHistoryRecord::AwardHistoryRecord(const AwardHistoryRecord &src)
    : owner(src.owner), date(src.date), count(src.count)
{
    memcpy(name, src.name, sizeof(name));
    memcpy(group, src.group, sizeof(group));
}

// FUNCTION: 0x00437AD0
Fesl::AwardHistoryRecord &Fesl::AwardHistoryRecord::operator=(const AwardHistoryRecord &other)
{
    owner = other.owner;
    date = other.date;
    count = other.count;
    for (int i = 0; i < 0x20; ++i)
        name[i] = other.name[i];
    for (int j = 0; j < 0x20; ++j)
        group[j] = other.group[j];
    return *this;
}

// Invokes the bound method with the transaction result.
// FUNCTION: 0x00437B40
void __cdecl FUN_00437B40(Fesl::MemberCallback *callback, int status, int value)
{
    callback->storage.method(callback->receiver, status, value);
}

// FUNCTION: 0x00437BB0
bool __cdecl Fesl::FUN_00437BB0(AchievementHistoryEntry a, AchievementHistoryEntry b)
{
    return PTR_FUN_00BF1E0C(&a, &b) < 0;
}

// FUNCTION: 0x00437BD0
bool __cdecl Fesl::FUN_00437BD0(AwardHistoryRecord a, AwardHistoryRecord b)
{
    return DAT_00BF1E10(&a, &b) < 0;
}

// FUNCTION: 0x00437BF0
Fesl::AchievementDefinitionEntry *Fesl::AchievementGroupEntry::GetEntryByIndex(int index)
{
    eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator it = entries.begin();
    eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator end = entries.end();
    while (it != end)
    {
        AchievementDefinitionEntry *result = &it->second;
        if (it->second.awardIndex == index)
            return result;
        ++it;
    }
    return 0;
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

__int64 FUN_00420BC0(short *, unsigned int);

static __forceinline void AppendEntriesLoop(Fesl::GroupMap::iterator cursor, DefinitionMap *, char *out, int *storage)
{
    DefinitionMap::iterator entry = cursor->second.entries.begin();
    DefinitionMap::iterator endEntry = cursor->second.entries.end();
    DefinitionMap::iterator cursorEntry = entry;
    for (; entry != endEntry; ++entry, ++cursorEntry)
    {
        if (cursorEntry->second.binary)
        {
            sprintf((char *)storage, "%s;%s;%d@", cursorEntry->second.key, cursorEntry->second.name,
                    cursorEntry->second.count);
            strcat(out + 0x80, (char *)storage);
        }
    }
}

// FUNCTION: 0x00437C80
void Fesl::AchievementManagerImpl::PrimarySlot18(char *out, unsigned int size)
{
    int storage[24];
    if (out && size > 0x80)
    {
        out[0x80] = 0;
        GroupMap::iterator group = groups.begin();
        GroupMap::iterator end = groups.end();
        GroupMap::iterator cursor = group;
        for (; group != end; ++group, ++cursor)
        {
            AppendEntriesLoop(cursor, &cursor->second.entries, out, storage);
        }
        __int64 checksum = FUN_00420BC0((short *)(out + 0x80), strlen(out + 0x80));
        sprintf(out, "%d;%I64d", 3, checksum);
    }
}

static __forceinline void CountEntriesLoop(Fesl::GroupMap::const_iterator cursor, const DefinitionMap *, int &n)
{
    DefinitionMap::const_iterator it = cursor->second.entries.begin();
    DefinitionMap::const_iterator end = cursor->second.entries.end();
    for (; it != end; ++it)
    {
        if (it->second.binary)
            ++n;
    }
}

// FUNCTION: 0x00437DC0
int Fesl::AchievementManagerImpl::PrimarySlot1C() const
{
    int count = 0;
    GroupMap::const_iterator g = groups.begin();
    GroupMap::const_iterator end = groups.end();
    GroupMap::const_iterator cursor = g;
    for (; g != end; ++g, ++cursor)
        CountEntriesLoop(cursor, &cursor->second.entries, count);
    int size = count * 0x60;
    if (size != 0)
        return size + 0x80;
    return 0;
}

// FUNCTION: 0x00437E20
void Fesl::ListenerList::Notify2(Callback2 callback, int a, int b)
{
    void **end = entries.end();
    ++dispatchDepth;
    for (void **entry = entries.begin(); entry != end; ++entry)
    {
        if (*entry)
            callback(*entry, a, b);
    }
    if (extraEntry)
        callback(extraEntry, a, b);
    --dispatchDepth;
}

// FUNCTION: 0x00437E70 eastl::insertion_sort

// FUNCTION: 0x00437F20 eastl::insertion_sort

// FUNCTION: 0x00438090
void Fesl::ListenerList::Notify1(Callback1 callback, int arg)
{
    void **end = entries.end();
    ++dispatchDepth;
    for (void **entry = entries.begin(); entry != end; ++entry)
    {
        if (*entry)
            callback(*entry, arg);
    }
    if (extraEntry)
        callback(extraEntry, arg);
    --dispatchDepth;
}

// FUNCTION: 0x004380E0
void Fesl::ListenerList::Notify3(Callback3 callback, int a, int b, int c)
{
    void **end = entries.end();
    ++dispatchDepth;
    for (void **entry = entries.begin(); entry != end; ++entry)
    {
        if (*entry)
            callback(*entry, a, b, c);
    }
    if (extraEntry)
        callback(extraEntry, a, b, c);
    --dispatchDepth;
}

// FUNCTION: 0x00438140 eastl::rbtree<Fesl::AchievementGrant *>::rbtree

// FUNCTION: 0x004381C0 eastl::rbtree<Fesl::AchievementGrant *>::find

// FUNCTION: 0x00438210
template <> bool eastl::operator<(const eastl::string &a, const eastl::string &b)
{
    const char *right = b.begin();
    const char *left = a.begin();
    int leftLength = a.end() - left;
    int rightLength = b.end() - right;
    unsigned result = (unsigned)std::char_traits<char>::compare(left, right, eastl::min_alt(leftLength, rightLength));
    if (result == 0)
    {
        if (leftLength < rightLength)
            result = 0xffffffffu;
        else
            result = (unsigned)(leftLength > rightLength);
    }
    return (int)result < 0;
}

namespace Fesl
{
// FUNCTION: 0x00438280
AchievementGrant *AchievementGrantList::Find(const char *name)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<AchievementGrant>::iterator it = values.begin(); it != values.end(); ++it)
    {
        if (strcmp(name, it->GetName()) == 0)
            return &*it;
    }
    return 0;
}

} // namespace Fesl
// FUNCTION: 0x00438300
Fesl::AchievementAward *Fesl::AchievementAwardList::FindOwned(const char *name, __int64 id)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<AchievementAward>::iterator it = values.begin(); it != values.end(); ++it)
    {
        AchievementAward *award = &*it;
        const AchievementService::Owner *owner = static_cast<const AchievementService::Owner *>(award->vf10());
        if (owner->id == id && strcmp(name, award->GetName()) == 0)
            return &*it;
    }
    return 0;
}

// FUNCTION: 0x004383A0
void Fesl::AchievementHistoryList::Sort(int(__cdecl *compare)(const AchievementHistoryEntry *,
                                                              const AchievementHistoryEntry *))
{
    if (compare)
        PTR_FUN_00BF1E0C = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_00437BB0);
    PTR_FUN_00BF1E0C = ::FUN_00437500;
}

// FUNCTION: 0x004383E0
void Fesl::AwardHistoryList::Sort(int(__cdecl *compare)(const AwardHistoryRecord *, const AwardHistoryRecord *))
{
    if (compare)
        DAT_00BF1E10 = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_00437BD0);
    DAT_00BF1E10 = reinterpret_cast<Compare>(::FUN_00437500);
}

// FUNCTION: 0x00438420 QueueMemberError
template void TransactorImpl::QueueMemberError<Fesl::AchievementGrant>(
    int, Fesl::AchievementGrant *, void (Fesl::AchievementGrant::*)(Fesl::TxnPacket *, int), unsigned);

// FUNCTION: 0x00438470 SendToMember
template void TransactorImpl::SendToMember<Fesl::AchievementGrant>(Fesl::TxnPacket *, Fesl::AchievementGrant *,
                                                                   void (Fesl::AchievementGrant::*)(Fesl::TxnPacket *,
                                                                                                    int),
                                                                   void *, unsigned);

// FUNCTION: 0x004384C0 eastl::ListBase<Fesl::AchievementHistoryEntry, eastl::allocator>::DoClear

// FUNCTION: 0x00438500 eastl::ListBase<Fesl::AwardHistoryRecord>::DoClear

// FUNCTION: 0x00438530 eastl::ListBase<Fesl::FeslDateTime>::DoClear

// FUNCTION: 0x00438560 eastl::list<Fesl::AwardHistoryRecord>::DoInsert

// FUNCTION: 0x004385C0 GetError

// FUNCTION: 0x00438600 eastl::rbtree<Fesl::AchievementGrant *, ...>::DoNukeSubtree

// FUNCTION: 0x00438690 eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>::pair

typedef void(__thiscall *ServiceCall)(Fesl::AchievementService *, Fesl::TxnPacket *,
                                      const Fesl::AchievementService::Owner *, const char **, unsigned,
                                      const Fesl::AchievementService::Source *);

typedef Fesl::GroupMap::value_type GroupEntry;

void __fastcall FUN_00441010(Fesl::AchievementManagerImpl *);

// FUNCTION: 0x004386F0 eastl::list<Fesl::AchievementHistoryEntry>::erase

// FUNCTION: 0x00438740 eastl::list<Fesl::AchievementHistoryEntry>::DoInsert

// FUNCTION: 0x004387A0 eastl::list<Fesl::AwardHistoryRecord, eastl::allocator>::erase

// FUNCTION: 0x004387F0
template <>
AttributeIterator eastl::lower_bound(AttributeIterator first, AttributeIterator last, const eastl::string &value,
                                     AttributeMap::value_compare)
{
    int count = last - first;
    if (count > 0)
    {
        const char *key = value.begin();
        int keyLength = value.end() - key;
        do
        {
            int half = count >> 1;
            AttributeIterator middle = first + half;
            const char *name = middle->first.begin();
            int nameLength = middle->first.end() - name;
            int result = std::char_traits<char>::compare(name, key, eastl::min_alt(nameLength, keyLength));
            if (result == 0)
            {
                if (nameLength < keyLength)
                    result = -1;
                else
                    result = nameLength > keyLength;
            }
            if (result < 0)
            {
                first = middle + 1;
                count -= half + 1;
            }
            else
                count = half;
        } while (count > 0);
    }
    return first;
}

// FUNCTION: 0x004388A0
template <>
DefinitionIterator eastl::lower_bound(DefinitionIterator first, DefinitionIterator last, const eastl::string &value,
                                      DefinitionMap::value_compare)
{
    int count = last - first;
    if (count > 0)
    {
        const char *key = value.begin();
        int keyLength = value.end() - key;
        do
        {
            int half = count >> 1;
            DefinitionIterator middle = first + half;
            const char *name = middle->first.begin();
            int nameLength = middle->first.end() - name;
            int result = std::char_traits<char>::compare(name, key, eastl::min_alt(nameLength, keyLength));
            if (result == 0)
                result = nameLength < keyLength ? -1 : (nameLength > keyLength ? 1 : 0);
            if (result < 0)
            {
                first = middle + 1;
                count = count - 1 - half;
            }
            else
            {
                count = half;
            }
        } while (count > 0);
    }
    return first;
}

// FUNCTION: 0x00438970
template <>
GroupIterator eastl::lower_bound(GroupIterator first, GroupIterator last, const eastl::string &value, GroupCompare)
{
    int count = last - first;
    if (count > 0)
    {
        const char *key = value.begin();
        int keyLength = value.end() - key;
        while (count > 0)
        {
            int half = count >> 1;
            GroupIterator middle = first + half;
            const char *name = middle->first.begin();
            int nameLength = middle->first.end() - name;
            int result = std::char_traits<char>::compare(name, key, eastl::min_alt(nameLength, keyLength));
            if (result == 0)
            {
                if (nameLength < keyLength)
                    result = -1;
                else
                    result = (nameLength > keyLength);
            }
            if (result < 0)
            {
                first = middle + 1;
                count = count + (-1 - half);
            }
            else
            {
                count = half;
            }
        }
    }
    return first;
}

// FUNCTION: 0x00438A30 eastl::uninitialized_copy_impl<eastl::generic_iterator<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>> *>>

// FUNCTION: 0x00438AC0 eastl::uninitialized_copy_impl<eastl::generic_iterator<eastl::basic_string<char> *>>

// FUNCTION: 0x00438B20 eastl::copy_backward_impl<0, eastl::random_access_iterator_tag>::do_copy<eastl::basic_string<char> *>

// FUNCTION: 0x00438B60 eastl::copy_backward_impl<0, eastl::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>> *>

// FUNCTION: 0x00438BD0 eastl::copy_impl<0, eastl::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>> *>

static __forceinline int TranslateError(int code)
{
    Fesl::AchievementManagerImpl *lookup = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    return lookup->TranslateError(code);
}

static __forceinline void NotifyHistoryResult(void *self, unsigned status)
{
    Fesl::AchievementManagerImpl *service = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    unsigned code = service->TranslateError(status);
    Fesl::AchievementManagerImpl *notify = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    notify->callbacks.Notify2(
        (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf0C), (int)self, code);
}

// FUNCTION: 0x00438C30
void FeslObjectImpl::FUN_00438C30(Fesl::TxnPacket *owner, int unused)
{
    if (!owner->HasError())
    {
        Fesl::NextChunkReader flag(owner);
        Fesl::AchievementHistoryPacket record;
        if (flag.ReadNextGroupHistory(&record))
        {
            do
            {
                AwardHistoryEntry value(*reinterpret_cast<const AwardRecordSource *>(&record));
                list.push_back(*reinterpret_cast<const Fesl::AwardHistoryRecord *>(&value));
            } while (flag.ReadNextGroupHistory(&record));
        }
        NotifyHistoryResult(this, 0);
    }
    else
    {
        NotifyHistoryResult(this, owner->GetStatus());
    }
}

namespace Fesl
{
// FUNCTION: 0x00438D40
AchievementGrant *AchievementGrantList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AchievementGrant>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

} // namespace Fesl
// FUNCTION: 0x00438D90 eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>::pair

// FUNCTION: 0x00438DF0 eastl::list<Fesl::AchievementHistoryEntry>::operator=

// FUNCTION: 0x00438E60 eastl::list<Fesl::AwardHistoryRecord>::operator=

// FUNCTION: 0x00438ED0 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::DoDestroyValues

static __forceinline ErrorMapBase *InitMapped(ErrorMapBase *self, int *v)
{
    *v = 0;
    return self;
}

namespace Fesl
{
// Whether the connection manager reports state 5 or 4 (asked anew each time).
static __forceinline bool IsOnline()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4);
}

} // namespace Fesl
// FUNCTION: 0x00438F30 eastl::ListBase<eastl::basic_string<char>>::DoClear

// FUNCTION: 0x00438F80 Fesl::AchievementHistoryList::`scalar deleting destructor'

// FUNCTION: 0x00438FB0 Fesl::AchievementGrant::~AchievementGrant

// FUNCTION: 0x00439030
void Fesl::AchievementGrant::vf2C()
{
    history.values.clear();
}

// FUNCTION: 0x00439050
void Fesl::AchievementGrant::FUN_00439050(Fesl::TxnPacket *owner, int unused)
{
    if (!owner->HasError())
    {
        Fesl::NextChunkReader flag(owner);
        Fesl::AchievementHistoryPacket record;
        if (flag.ReadNextHistory(&record))
        {
            do
            {
                Fesl::AchievementHistoryEntry entry(&record);
                history.values.push_back(entry);
            } while (flag.ReadNextHistory(&record));
        }

        Fesl::AchievementManagerImpl *result = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int status = result->TranslateError(0);
        result = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        result->callbacks.Notify2(
            (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf10), (int)this,
            status);
    }
    else
    {
        int status = owner->GetStatus();
        Fesl::AchievementManagerImpl *result = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        status = result->TranslateError(status);
        result = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        result->callbacks.Notify2(
            (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf10), (int)this,
            status);
    }
}

// Processes records and schedules the resulting callback.
// From src/ThirdParty_Fesl/0x00439160_FUN_00439160.cpp
// FUNCTION: 0x00439160
void Fesl::AchievementGroup::FUN_00439160(Fesl::TxnPacket *owner, int unused)
{
    int result;
    if (!owner->HasError())
    {
        vf0C();
        Fesl::NextChunkReader flag(owner);
        Fesl::AchievementHistoryPacket record;
        if (flag.ReadNextGroupHistory(&record))
        {
            do
            {
                Fesl::AchievementHistoryEntry dest(&record);
                Fesl::AchievementGrant *entry = static_cast<Fesl::AchievementGrant *>(awards.Find(record.text10));
                entry->history.values.push_back(dest);
            } while (flag.ReadNextGroupHistory(&record));
        }
        Fesl::AchievementManagerImpl *manager =
            static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        result = manager->TranslateError(0);
    }
    else
    {
        int code = owner->GetStatus();
        Fesl::AchievementManagerImpl *manager =
            static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        result = manager->TranslateError(code);
    }
    Fesl::AchievementManagerImpl *manager = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    manager->callbacks.Notify2(
        (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf1C), (int)this, result);
}

// Scalar deleting destructor of FeslUnknown_00439280 (vftable 0x00AE5674, base 0x00AE1A0C).
// FUNCTION: 0x00439280 Fesl::AwardHistoryList::`scalar deleting destructor'

// FUNCTION: 0x004392B0 Fesl::AchievementAward::~AchievementAward

namespace Fesl
{
// Empties the history.
// FUNCTION: 0x00439330
void AchievementAward::vf34()
{
    history.values.clear();
}

} // namespace Fesl
// FUNCTION: 0x00439350
void Fesl::AchievementAward::vf2C(AchievementService::DateRange *range)
{
    history.values.clear();
    char buffer[256];
    TxnPacket fields(buffer, 256);
    const char *p = name;
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->GetAchievementHistoriesByGroup(&fields, &owner, &p, 1, range, 0);
    Transactor *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
    void (FeslObjectImpl::*method)(TxnPacket *, int) = &FeslObjectImpl::FUN_00438C30;
    service->SendWithCallback(&fields, MemberCallback(FUN_00437B40, this, &method, sizeof(method)), 0, 10000);
}

static __forceinline void CopyEntryCount(int &out, Fesl::AchievementDefinitionEntry *entry)
{
    if (entry)
        out = entry->count;
}

static __forceinline Fesl::MemberCallback AwardCallback(Fesl::AchievementGrant *award, AwardCompletion method)
{
    Fesl::MemberCallback callback;
    callback.Init(::FUN_00437B40, award, &method, sizeof(method));
    return callback;
}

static __forceinline Fesl::MemberCallback GroupCallback(Fesl::AchievementGroup *group, GroupCompletion method)
{
    Fesl::MemberCallback callback;
    callback.Init(::FUN_00437B40, group, &method, sizeof(method));
    return callback;
}

static __forceinline void QueueAwardFailure(Fesl::AchievementAward *self, int code)
{
    TransactorImpl *p = static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
    p->QueueMemberError(TranslateError(code), self, &Fesl::AchievementAward::FUN_0043E640, 0);
}

static __forceinline bool SendAwardEntry(Fesl::AchievementAward *self, Fesl::AchievementDefinitionEntry *item)
{
    if (!item)
        return false;
    char buffer[256];
    Fesl::TxnPacket fields(buffer, 256);
    const char *value = item->key;
    Fesl::AchievementManagerImpl *lookup = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    Fesl::AchievementService *service = static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1());
    // Preserve the slot address across GetClient(), then read the function.
    ServiceCall &operation = (*reinterpret_cast<ServiceCall **>(service))[11];
    operation(service, &fields, &self->owner, &value, 1, lookup->GetClient());
    static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1())
        ->vf00()
        ->SendToMember(&fields, self, &Fesl::AchievementAward::FUN_0043E640, 0, 10000);
    return true;
}

// FUNCTION: 0x00439420 eastl::fixed_map<Fesl::AchievementGrant *,int,50,1,eastl::less<Fesl::AchievementGrant *>,eastl::allocator>::fixed_map

namespace Fesl
{
// FUNCTION: 0x00439480 Fesl::AchievementAward::AchievementAward

} // namespace Fesl
// From src/ThirdParty_Fesl/0x00439520_FUN_00439520.cpp
// Inserts a node into the tree, taking storage from its free list when
// available.
// FUNCTION: 0x00439520 eastl::rbtree<Fesl::AchievementGrant *,eastl::pair<Fesl::AchievementGrant * const,int>,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator>,eastl::use_first<eastl::pair<Fesl::AchievementGrant * const,int> >,1,1>::DoInsertValueImpl
template ErrorTree::iterator ErrorTree::DoInsertValueImpl(ErrorTree::node_type *pNodeParent,
                                                          const ErrorTree::value_type &value, bool bForceToLeft);

// FUNCTION: 0x004395A0
bool __cdecl Fesl::FUN_004395A0(AchievementGrant a, AchievementGrant b)
{
    return PTR_FUN_00BF1E00(&a, &b) < 0;
}

// FUNCTION: 0x004395E0
bool __cdecl Fesl::FUN_004395E0(AchievementAward a, AchievementAward b)
{
    return DAT_00BF1E08(&a, &b) < 0;
}

// FUNCTION: 0x00439620 Fesl::AchievementGrant::`scalar deleting destructor'

// FUNCTION: 0x00439640
void Fesl::AchievementGrant::vf24(AchievementService::DateRange *range)
{
    history.values.clear();
    if (!FUN_0041E260())
        goto offline;
    if (FUN_0041E260()->GetConnectionState() != 5 && FUN_0041E260()->GetConnectionState() != 4)
        goto offline;
    goto online;
offline: {
    TransactorImpl *transactor = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
    AchievementManagerImpl *manager = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    int code = manager->TranslateError(-707);
    AwardCompletion method = &AchievementGrant::FUN_00439050;
    QueueCallback queue = reinterpret_cast<QueueCallback>(&ErrorQueue::FUN_00420FF0);
    (transactor->errors.*queue)(code, MemberCallback(FUN_00437B40, this, &method, sizeof(method)), 0);
    return;
}
online: {
    char buffer[256];
    TxnPacket request(buffer, 256);
    const char *names = name;
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->GetAchievementHistories(&request, &owner, &names, 1, range, 0);
    TransactorImpl *dispatcher = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
    dispatcher->SendWithCallback(&request, AwardCallback(this, &AchievementGrant::FUN_00439050), 0, 10000);
}
}

// FUNCTION: 0x004397C0
void Fesl::AchievementGroup::vf18(AchievementService::DateRange *range)
{
    bool ready = false;
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->GetConnectionState() == 5)
            ready = true;
        else if (FUN_0041E260()->GetConnectionState() == 4)
            ready = true;
    }
    if (!ready)
    {
        AchievementManagerImpl *manager = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int error = manager->TranslateError(-707);
        AchievementManagerImpl *listeners = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        listeners->callbacks.Notify2(
            (ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf1C), (int)this, error);
        return;
    }
    char buffer[256];
    TxnPacket request(buffer, 256);
    const char *names = name;
    AchievementService::Owner owner;
    UserManagerImpl *users = static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
    owner.id = static_cast<UserInfo *>(users->GetCurrentUser())->GetUnk88();
    owner.type = 1;
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->GetAchievementHistoriesByGroup(&request, &owner, &names, 1, range, 0);
    TransactorImpl *dispatcher = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
    dispatcher->SendWithCallback(&request, GroupCallback(this, &AchievementGroup::FUN_00439160), 0, 10000);
}

// FUNCTION: 0x00439930 Fesl::AchievementAward::`scalar deleting destructor'

// FUNCTION: 0x00439950
bool Fesl::AttributedRecord::GetAttribute(const char *key, char *output, unsigned size)
{
    eastl::string str(key);
    AttributeMap::iterator result = attributes.find(str);
    if (result == attributes.end())
    {
        strncpy(output, "", size);
        return false;
    }
    if (!result->second.begin())
        *output = 0;
    else
        strncpy(output, result->second.begin(), size);
    return true;
}

// FUNCTION: 0x00439A80
bool Fesl::AchievementGroupEntry::GetEntryAttribute(int index, const char *key, char *out, unsigned size)
{
    for (eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator it = entries.begin();
         it != entries.end(); ++it)
    {
        AchievementDefinitionEntry &entry = it->second;
        if (entry.awardIndex == index)
            return entry.GetAttribute(key, out, size);
    }
    return false;
}

// FUNCTION: 0x00439AD0
Fesl::AchievementDefinitionEntry *Fesl::AchievementGroupEntry::FindEntry(const char *key)
{
    eastl::string str(key);
    DefinitionMap::iterator result = entries.find(str);
    if (result == entries.end())
        return 0;
    return &result->second;
}

namespace Fesl
{
// The definition record's implicit destructor: vf30 calls its out-of-line copy on its early returns.
// FUNCTION: 0x00439BC0 Fesl::AchievementDefinitionEntry::~AchievementDefinitionEntry

} // namespace Fesl
// FUNCTION: 0x00439D00 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::reserve

// Copies the achievement record, including its timestamp and linked entries.
// FUNCTION: 0x00439DA0 Fesl::AchievementGrant::AchievementGrant

// FUNCTION: 0x00439E70
Fesl::AchievementGrant &Fesl::AchievementGrant::operator=(const AchievementGrant &other)
{
    for (int i = 0; i < 32; i++)
        key[i] = other.key[i];
    for (int i = 0; i < 32; i++)
        name[i] = other.name[i];
    count = other.count;
    owner = other.owner;
    date = other.date;
    history.values = other.history.values;
    return *this;
}

template __declspec(noinline) void TransactorImpl::QueueMemberError<Fesl::AchievementAward>(
    int, Fesl::AchievementAward *, void (Fesl::AchievementAward::*)(Fesl::TxnPacket *, int), unsigned);

template __declspec(noinline) void TransactorImpl::SendToMember<Fesl::AchievementAward>(
    Fesl::TxnPacket *, Fesl::AchievementAward *, void (Fesl::AchievementAward::*)(Fesl::TxnPacket *, int), void *,
    unsigned);

// FUNCTION: 0x00439EF0
Fesl::AchievementAward &Fesl::AchievementAward::operator=(const AchievementAward &other)
{
    for (int i = 0; i < 32; ++i)
        name[i] = other.name[i];
    for (int i = 0; i < 32; ++i)
        text24[i] = other.text24[i];
    for (int i = 0; i < 32; ++i)
        text44[i] = other.text44[i];
    owner = other.owner;
    index = other.index;
    history.values = other.history.values;
    return *this;
}

// FUNCTION: 0x00439F80 eastl::rbtree<Fesl::AchievementGrant *,eastl::pair<Fesl::AchievementGrant * const,int>,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator>,eastl::use_first<eastl::pair<Fesl::AchievementGrant * const,int> >,1,1>::DoInsertValue
template eastl::pair<ErrorTree::iterator, bool> ErrorTree::DoInsertValue(const ErrorTree::value_type &value,
                                                                         eastl::true_type);

namespace Fesl
{
// FUNCTION: 0x0043A010 Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::`scalar deleting destructor'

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

static __forceinline AchievementDefinitionEntry *FindAward(AchievementManagerImpl &manager, const char *name,
                                                           const char *group)
{
    AchievementGroupEntry *entries = manager.FindGroup(group);
    if (!entries)
        return 0;
    return entries->FindEntry(name);
}

} // namespace Fesl
// FUNCTION: 0x0043AEA0
int Fesl::AchievementGrant::vf18()
{
    FUN_0043A0D0();
    return count;
}

// FUNCTION: 0x0043AEB0
bool Fesl::AchievementGrant::HasDate()
{
    FUN_0043A0D0();
    return 0 < count;
}

// FUNCTION: 0x0043A0D0
void Fesl::AchievementGrant::FUN_0043A0D0()
{
    if (!IsOffline() && FUN_0041E260())
    {
        if (FUN_0041E260()->GetConnectionState() == 5)
            return;
        if (FUN_0041E260()->GetConnectionState() == 4)
            return;
    }
    AchievementManagerImpl *manager = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    GroupMap::mapped_type *group = manager->FindGroup(key);
    if (group)
        CopyEntryCount(count, group->FindEntry(name));
}

namespace Fesl
{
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

// The number of award definitions in the award's group, -1 while offline.
// FUNCTION: 0x0043A260
int AchievementAward::vf08()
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
int AchievementAward::vf0C()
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

static __forceinline void Notify(void (AchievementManagerListener::*callback)(AchievementAward *, int),
                                 AchievementAward *award, int result)
{
    AchievementManagerImpl *manager = GetAchievementManager();
    manager->callbacks.Notify2(callback, award, result);
}

// One attribute of the current definition.
// FUNCTION: 0x0043A370
bool AchievementAward::vf14(const char *key, char *out, unsigned size)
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
bool AchievementAward::vf18(int i, const char *key, char *out, unsigned size)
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

static __forceinline void CopyName(char *out, const char *name)
{
    if (!name)
        out[0] = 0;
    else
        strncpy(out, name, 32);
}

} // namespace Fesl
// FUNCTION: 0x0043A470
void Fesl::AchievementAward::SetIndex(int value)
{
    AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    AchievementGroupEntry *result = service->FindGroup(name);
    if (value >= 0 && value < static_cast<int>(result->entries.size()))
        index = value;
}

// FUNCTION: 0x00439C00
Fesl::AchievementGroupEntry *Fesl::AchievementManagerImpl::FindGroup(const char *group)
{
    eastl::string key(group);
    GroupMap::iterator it = groups.find(key);
    if (it == groups.end())
        return 0;
    return &it->second;
}

namespace Fesl
{
// FUNCTION: 0x0043A4C0 Fesl::AttributedRecord::`scalar deleting destructor'

} // namespace Fesl
// FUNCTION: 0x0043A510
void FeslRecord::FUN_0043A510()
{
    value.Fesl::AchievementDefinitionEntry::~AchievementDefinitionEntry();
    key.~basic_string();
}

// FUNCTION: 0x0043A570
inline Fesl::AchievementDefinitionEntry::AchievementDefinitionEntry()
{
    *key = 0;
    points = -1;
    awardIndex = -1;
    count = 0;
    binary = false;
}

// FUNCTION: 0x0043A630 eastl::insertion_sort<eastl::ListIterator<Fesl::AchievementGrant, ...>>

// FUNCTION: 0x0043A770 eastl::insertion_sort

// FUNCTION: 0x0043A8C0 eastl::ListBase<Fesl::AchievementGrant, eastl::allocator>::DoClear

// FUNCTION: 0x0043A900 eastl::ListBase<Fesl::AchievementAward, eastl::allocator>::DoClear

// FUNCTION: 0x0043A9E0 eastl::vector<eastl::basic_string<char>>::DoInsertValue

// FUNCTION: 0x0043AB40 eastl::list<Fesl::AchievementGrant,eastl::allocator>::DoInsert<eastl::ListIterator<Fesl::AchievementGrant,Fesl::AchievementGrant const *,Fesl::AchievementGrant const &> >

// FUNCTION: 0x0043ABA0 eastl::rbtree<Fesl::AchievementGrant *,eastl::pair<Fesl::AchievementGrant * const,int>,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator>,eastl::use_first<eastl::pair<Fesl::AchievementGrant * const,int> >,1,1>::DoInsertValue

// FUNCTION: 0x0043AC60 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::DoInsertValue

// FUNCTION: 0x0043ADA0 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::DoAssignFromIterator

// FUNCTION: 0x0043AED0
void Fesl::AchievementGrantList::Sort(Compare compare)
{
    if (compare)
        PTR_FUN_00BF1E00 = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_004395A0);
    PTR_FUN_00BF1E00 = ::FUN_004372D0;
}

namespace Fesl
{
// FUNCTION: 0x0043AF10
void AchievementAwardList::Sort(Compare compare)
{
    if (compare)
        DAT_00BF1E08 = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_004395E0);
    DAT_00BF1E08 = FUN_004373A0;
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
            AchievementAward *award = ownedAwards.FindOwned(achievement.group, achievement.owner.id);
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
                AchievementAward item;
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

} // namespace Fesl
// FUNCTION: 0x0043B260 eastl::vector<eastl::pair<eastl::basic_string<char>, eastl::basic_string<char>>>::insert

// FUNCTION: 0x0043B2C0
void __stdcall FUN_0043B2C0(FeslRecord *first, FeslRecord *last)
{
    for (; first < last; ++first)
        first->~FeslRecord();
}

// FUNCTION: 0x0043B340 eastl::list<Fesl::AchievementGrant>::erase

namespace Fesl
{
// Rebuilds the list from the entries in each group.
// From src/ThirdParty_Fesl/0x0043B390_FUN_0043B390.cpp
// FUNCTION: 0x0043B390
void AchievementManagerImpl::FUN_0043B390()
{
    granted.values.clear();
    for (GroupMap::iterator group = groups.begin(); group != groups.end(); ++group)
    {
        if (group->second.indexed != 1)
            AppendGroupEntries(group, &group->second.entries, granted.values);
    }
}

} // namespace Fesl
// FUNCTION: 0x0043B620
void *Fesl::AchievementManagerImpl::PrimarySlot2C(const char *name)
{
    if (!name || !*name)
        return 0;
    if ((int)granted.Count() <= 0)
    {
        FUN_0043B390();
        return granted.Find(name);
    }
    AchievementGrant *award = granted.Find(name);
    if (!award)
    {
        FUN_0043B390();
        award = granted.Find(name);
    }
    if (FUN_00436E80())
    {
        UserManagerImpl *users = static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
        AchievementService::Owner owner(static_cast<UserInfo *>(users->GetCurrentUser())->GetUnk88());
        award->SetOwner(&owner);
    }
    return award;
}

namespace Fesl
{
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
            AchievementAward award;
            const char *name = it->second.name;
            if (!name)
                *award.name = 0;
            else
                strncpy(award.name, name, sizeof(award.name));
            UserManagerImpl *users = static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
            UserInfo *user = static_cast<UserInfo *>(users->GetCurrentUser());
            award.owner = AchievementService::Owner(user->GetUnk88());
            SetAwardIndex(award, award.AchievementAward::vf0C());
            awards.values.push_back(award);
        }
    }
}

} // namespace Fesl
// FUNCTION: 0x0043B8F0
void *Fesl::AchievementManagerImpl::PrimarySlot30()
{
    if (!FUN_0041E260())
        goto fail;
    if (FUN_0041E260()->GetConnectionState() == 5)
        goto success;
    if (FUN_0041E260()->GetConnectionState() != 4)
    {
    fail:
        return 0;
    }
success:
    if ((int)awards.Count() <= 0)
        FUN_0043B6F0();
    return &awards;
}

// FUNCTION: 0x0043B950
void *Fesl::AchievementManagerImpl::PrimarySlot34(const char *s)
{
    if (s && *s && FUN_00436E80())
    {
        if (static_cast<int>(awards.Count()) <= 0)
            FUN_0043B6F0();
        return awards.Find(s);
    }
    return 0;
}

// Reads achievements and dispatches the completion callback.
// From src/ThirdParty_Fesl/0x0043B9A0_FUN_0043B9A0.cpp
// FUNCTION: 0x0043B9A0
void Fesl::AchievementManagerImpl::FUN_0043B9A0(Fesl::TxnPacket *input, int unused)
{
    if (!input->HasError())
    {
        Fesl::NextChunkReader it(input);
        Fesl::AchievementDefinitionRecord a;
        if (it.ReadNextDefinition(&a))
        {
            do
            {
                Fesl::AchievementGrant d;
                strncpy(d.key, a.group, 32);
                strncpy(d.name, a.name, 32);
                d.count = a.count;
                d.owner = a.owner;
                d.date = a.date;
                ownedGrants.values.push_back(d);
            } while (it.ReadNextDefinition(&a));
        }
        if (!ownedGrants.Count())
            FUN_0041E7B0(0x41434849, 0x45564e5a, 0);
        Fesl::AchievementManagerImpl *svc = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int result = svc->TranslateError(0);
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            result);
    }
    else
    {
        unsigned code = input->GetStatus();
        Fesl::AchievementManagerImpl *svc = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int result = svc->TranslateError(code);
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            result);
    }
}

namespace Fesl
{
// One attribute of the group (folded with FeslUnknown_00437050::vf10, 0x0043A200).
bool AchievementAward::vf1C(const char *key, char *out, unsigned size)
{
    if (IsOnline())
    {
        AchievementGroupEntry *group = GetAchievementManager()->FindGroup(name);
        if (group)
            return group->GetAttribute(key, out, size);
    }
    return false;
}

} // namespace Fesl
// Copies response achievements into the pending list and queues completion.
// From src/ThirdParty_Fesl/0x0043BBD0_FUN_0043BBD0.cpp
// FUNCTION: 0x0043BBD0
void AchievementManagerCallbacks::FUN_0043BBD0(Fesl::TxnPacket *owner, int unused)
{
    if (!owner->HasError())
    {
        Fesl::NextChunkReader chunks(owner);
        // The achievement records are read through the shared record walk (0x004263A0) over the chunk reader.
        Fesl::AchievementRecordReader &iterator = reinterpret_cast<Fesl::AchievementRecordReader &>(chunks);
        Fesl::AchievementRecord achievement;
        while (iterator.ReadNextAchievement(&achievement))
        {
            Fesl::AchievementGrant record;
            strncpy(record.name, achievement.name, 32);
            Fesl::AchievementDefinitionEntry *found = FindDefinition(groups, achievement.name);
            if (found)
            {
                const char *name = found->name;
                if (name == 0)
                    record.key[0] = 0;
                else
                    strncpy(record.key, name, 32);
                record.count = achievement.count;
                record.owner = achievement.owner;
                record.date = achievement.date;
                ownedGrants.values.push_back(record);
            }
        }
        if (!ownedGrants.Count())
            FUN_0041E7B0(0x41434849, 0x45564e5a, 0);
        Fesl::AchievementManagerImpl *errors = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            errors->TranslateError(0));
    }
    else
    {
        int code = owner->GetStatus();
        Fesl::AchievementManagerImpl *errors = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            errors->TranslateError(code));
    }
}

// Clears the pending list and starts a request when the service is ready.
// From src/ThirdParty_Fesl/0x0043BE50_FUN_0043BE50.cpp
// FUNCTION: 0x0043BE50
void Fesl::AchievementManagerImpl::PrimarySlot48(const void *owners, unsigned count, const char **names,
                                                 unsigned nameCount)
{
    ownedAwards.values.clear();
    do
    {
        if (!FUN_0041E260())
            break;
        if (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4)
        {
            TxnPacket request;
            static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
                ->GetOwnerAchievementsByGroup(&request, static_cast<const AchievementService::Owner *>(owners), count,
                                              names, nameCount, 0);
            static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
                ->vf00()
                ->SendRequest(&request, this, &AchievementManagerImpl::FUN_0043AF50, 0, 10000);
            return;
        }
    } while (false);
    AchievementManagerImpl *e = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    callbacks.Notify1(&AchievementManagerListener::vf24, e->TranslateError(-707));
}

// Forward declaration; defined below FUN_0043C940 so FUN_0043C940 emits in the next pass (0x0043C940).
template <> int &ErrorMapBase::operator[](Fesl::AchievementGrant *const &key);

// FUNCTION: 0x0043BFD0
template <> AttributeMap::insert_return_type AttributeMap::insert(const value_type &value)
{
    iterator last;
    iterator node;
    {
        AttributeMap *__restrict range = this;
        last = range->end();
        node = eastl::lower_bound(range->begin(), last, value.first, mValueCompare);
    }
    if (node != last && !mValueCompare(value, *node))
        return insert_return_type(node, false);
    return insert_return_type(base_type::insert(node, value), true);
}

// FUNCTION: 0x0043C030 eastl::list<Fesl::AchievementGrant>::operator=

namespace Fesl
{
// FUNCTION: 0x0043C0A0 Fesl::AchievementGrantList::`scalar deleting destructor'

} // namespace Fesl
// FUNCTION: 0x0043C0D0 Fesl::AchievementAwardList::`scalar deleting destructor'

// FUNCTION: 0x0043C100
Fesl::AttributedRecord::AttributedRecord(const AttributedRecord &other) : displayName(other.displayName)
{
    attributes.reserve(other.attributes.size());
    attributes.assign(other.attributes.begin(), other.attributes.end());
    strcpy(name, other.name);
}

// FUNCTION: 0x0043C190
Fesl::AttributedRecord &Fesl::AttributedRecord::operator=(const AttributedRecord &other)
{
    attributes.reserve(other.attributes.size());
    attributes.assign(other.attributes.begin(), other.attributes.end());
    strcpy(name, other.name);
    displayName = other.displayName;
    return *this;
}

// FUNCTION: 0x0043C1F0
void Fesl::AttributedRecord::SetAttribute(const char *a, const char *b)
{
    eastl::string first(a);
    eastl::string second(b);
    attributes.insert(AttributePair(first, second));
}

// The group definition record: an empty attribute map and name, an empty entry map.
// FUNCTION: 0x0043C330
Fesl::AchievementGroupEntry::AchievementGroupEntry()
{
    indexed = 0;
}

// FUNCTION: 0x0043C3A0
Fesl::AchievementDefinitionEntry::AchievementDefinitionEntry(const AchievementDefinitionEntry &other)
    : AttributedRecord(other), points(other.points), awardIndex(other.awardIndex), count(other.count), date(other.date),
      binary(other.binary)
{
    strcpy(key, other.key);
}

// FUNCTION: 0x0043C430
Fesl::AchievementDefinitionEntry &Fesl::AchievementDefinitionEntry::operator=(const AchievementDefinitionEntry &rhs)
{
    AttributedRecord::operator=(rhs);
    strcpy(key, rhs.key);
    points = rhs.points;
    awardIndex = rhs.awardIndex;
    count = rhs.count;
    date = rhs.date;
    binary = rhs.binary;
    return *this;
}

void *FUN_0041E210(size_t);

struct InlineString : eastl::string
{
    __forceinline explicit InlineString(const char *src) : eastl::string(src)
    {
    }
    __forceinline const char *Begin() const
    {
        return mpBegin;
    }
    __forceinline const char *End() const
    {
        return mpEnd;
    }
    __forceinline const eastl::allocator &Alloc() const
    {
        return mAllocator;
    }
};

struct InlineStringCopy
{
    char *mpBegin;
    char *mpEnd;
    char *mpCapacity;
    eastl::allocator mAllocator;

    __forceinline explicit InlineStringCopy(const InlineString &other)
        : mpBegin(0), mpEnd(0), mpCapacity(0), mAllocator(other.Alloc())
    {
        const char *copyEnd = other.End();
        const char *copyBegin = other.Begin();
        size_t len = static_cast<size_t>(copyEnd - copyBegin) + 1;
        if (len > 1)
        {
            mpBegin = static_cast<char *>(mAllocator.allocate(len, 0));
            mpEnd = mpBegin;
            mpCapacity = mpBegin + len;
        }
        else
        {
            mpBegin = reinterpret_cast<char *>(&eastl::gEmptyString);
            mpEnd = mpBegin;
            mpCapacity = mpBegin + 1;
        }
        char *dst = mpBegin;
        memmove(dst, copyBegin, static_cast<size_t>(copyEnd - copyBegin));
        mpEnd = dst + (copyEnd - copyBegin);
        *mpEnd = 0;
    }
};

struct InlineStringVector : StringVector
{
    __forceinline void PushInline(const InlineString &s)
    {
        if (mpEnd < mpCapacity)
        {
            eastl::string *p = mpEnd++;
            new (p) InlineStringCopy(s);
        }
        else
        {
            DoInsertValue(mpEnd, s);
        }
    }
};

// FUNCTION: 0x0043C480
void Fesl::AchievementManagerImpl::CollectOfflineGroupNames(const char ***out, unsigned *count)
{
    InlineStringVector v;
    for (Fesl::GroupMap::iterator g = groups.begin(); g != groups.end(); ++g)
    {
        for (eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::iterator i = g->second.entries.begin();
             i != g->second.entries.end(); ++i)
        {
            if (i->second.count > 0 && i->second.binary)
            {
                InlineString s(i->second.key);
                v.PushInline(s);
            }
        }
    }
    int nTotal = v.size();
    *count = nTotal;
    if (nTotal)
    {
        Fesl::AllocatorImpl *alloc = Fesl::Allocator::GetInstance();
        unsigned num = v.size();
        const char **result = static_cast<const char **>(alloc->vf07_Allocate(num * sizeof(const char *), 2));
        StringVector::iterator e = v.begin();
        FUN_0043B390();
        int idx = 0;
        for (; e != v.end(); ++e, ++idx)
        {
            const char *name = e->c_str();
            result[idx] = granted.Find(name)->GetName();
        }
        *out = result;
    }
}

// FUNCTION: 0x0043C740
void Fesl::AchievementManagerImpl::PrimarySlot38(const void *owners, unsigned count, const char **names,
                                                 unsigned nameCount)
{
    ownedGrants.values.clear();
    bool ready = false;
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->GetConnectionState() == 5)
            ready = true;
        else if (FUN_0041E260()->GetConnectionState() == 4)
            ready = true;
    }
    if (!ready)
    {
        AchievementManagerImpl *mgr = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        callbacks.Notify1(&AchievementManagerListener::OnAwardsRetrieved, mgr->TranslateError(-707));
        return;
    }
    TxnPacket fields;
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->GetOwnerAchievementsByGroup(&fields, static_cast<const AchievementService::Owner *>(owners), count, names,
                                      nameCount, 0);
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->vf00()
        ->SendRequest(&fields, this, &AchievementManagerImpl::FUN_0043B9A0, 0, 10000);
}

// FUNCTION: 0x0043C840
void Fesl::AchievementManagerImpl::PrimarySlot3C(const void *owners, unsigned count, const char **names,
                                                 unsigned nameCount)
{
    ownedGrants.values.clear();
    bool ready = false;
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->GetConnectionState() == 5)
            ready = true;
        else if (FUN_0041E260()->GetConnectionState() == 4)
            ready = true;
    }
    if (!ready)
    {
        AchievementManagerImpl *errors = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int e = errors->TranslateError(-0x2c3);
        callbacks.Notify1((ListenerList::Callback1)Fesl::ListenerSlot(&AchievementManagerListener::OnAwardsRetrieved),
                          e);
        return;
    }
    {
        TxnPacket fields;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->GetOwnerAchievements(&fields, static_cast<const AchievementService::Owner *>(owners), count, names,
                                   nameCount, 0);
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->vf00()
            ->SendRequest(&fields, this,
                          static_cast<TransactorImpl::DefinitionCallback>(&AchievementManagerCallbacks::FUN_0043BBD0),
                          0, 10000);
    }
}

// Folded virtual methods on Fesl::AchievementManagerImpl.
int Fesl::AchievementManagerImpl::GetStatus() const
{
    return lastStatus;
}

// FUNCTION: 0x0043C940
void Fesl::AchievementManagerImpl::FUN_0043C940(TxnPacket *input, AchievementGrantList *handler)
{
    AwardResults results;
    int status;
    if (!input->HasError())
    {
        ExceptionListReader it;
        it.index = 0;
        struct
        {
            int data[8];
        } namebuf;
        char *name = (char *)&namebuf;
        name[0] = 0;
        int value = 0;
        it.owner = input;
        while (it.ReadNext(name, 32, &value))
        {
            AchievementGrant *key = handler->Find(name);
            int saved = value;
            results.errors[key] = saved;
            name[0] = 0;
            value = 0;
        }
        AchievementRecordReader iter(input);
        AchievementRecord achievement;

        while (iter.ReadNextAchievement(&achievement))
            handler->Find(achievement.name)->count = achievement.count;
        FUN_0041E7B0(0x41434849, 0x45564e52, 0);
        unsigned code = input->GetStatus();
        AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        status = service->TranslateError(code);
        callbacks.Notify3((ListenerList::Callback3)Fesl::ListenerSlot(&AchievementManagerListener::OnClientError),
                          (int)handler, status, (int)&results);
    }
    else
    {
        unsigned code = input->GetStatus();
        if (code == 0x4a4d)
        {
            AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            status = service->TranslateError(-711);
        }
        else
        {
            code = input->GetStatus();
            AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            status = service->TranslateError(code);
        }
        callbacks.Notify3((ListenerList::Callback3)Fesl::ListenerSlot(&AchievementManagerListener::OnClientError),
                          (int)handler, status, (int)&results);
    }
    handler->~AchievementGrantList();
    Allocator::GetInstance()->vf08_Free(handler, 2);
}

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

// FUNCTION: 0x0043CB30 eastl::pair<eastl::basic_string<char, eastl::allocator>, Fesl::AchievementDefinitionEntry>::pair

// FUNCTION: 0x0043CB70 eastl::uninitialized_copy_impl

namespace
{
static __forceinline void CopyDefinition(Fesl::AchievementDefinitionEntry *output,
                                         const Fesl::AchievementDefinitionEntry *input)
{
    *static_cast<Fesl::AttributedRecord *>(output) = *input;
    strcpy(output->key, input->key);
    output->points = input->points;
    output->awardIndex = input->awardIndex;
    output->count = input->count;
    output->date = input->date;
    output->binary = input->binary;
}

} // namespace
// FUNCTION: 0x0043CBE0 eastl::copy_impl<0,std::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementDefinitionEntry> *,eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementDefinitionEntry> *>
template <>
template <>
DefinitionPair *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(DefinitionPair *first,
                                                                                           DefinitionPair *last,
                                                                                           DefinitionPair *dest)
{
    if (first != last)
    {
        do
        {
            if (first != dest)
                dest->first.assign(first->first.begin(), first->first.end());
            CopyDefinition(&dest->second, &first->second);
            ++dest;
            ++first;
        } while (first != last);
    }
    return dest;
}

// FUNCTION: 0x0043CC90 eastl::copy_backward_impl<0,std::random_access_iterator_tag>::do_copy
template <>
template <>
DefinitionPair *eastl::copy_backward_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(
    DefinitionPair *first, DefinitionPair *last, DefinitionPair *dest)
{
    while (last != first)
    {
        --last;
        --dest;
        dest->first = last->first;
        CopyDefinition(&dest->second, &last->second);
    }
    return dest;
}

namespace Fesl
{
// The dispatcher stores the x86 virtual member thunk as a single function pointer.
template <class Method> static __forceinline ListenerList::Callback3 ListenerCallback(Method method)
{
    typedef char SingleWordMethod[sizeof(Method) == sizeof(ListenerList::Callback3) ? 1 : -1];
    ListenerList::Callback3 dispatch;
    memcpy(&dispatch, &method, sizeof(dispatch));
    return dispatch;
}

} // namespace Fesl
// FUNCTION: 0x0043CD40
bool FUN_0043CD40(Fesl::AchievementGroup a, Fesl::AchievementGroup b) throw()
{
    return DAT_00BF1E04(&a, &b) < 0;
}

// FUNCTION: 0x0043CDA0
Fesl::AchievementGroup::AchievementGroup()
{
    if (Transactions())
    {
        Transactions()->CancelByOwner(this);
    }
    name[0] = 0;
}

// FUNCTION: 0x0043CE30 Fesl::AchievementGroup::`scalar deleting destructor'

const char *Fesl::AchievementGroup::GetName() const
{
    return name;
}

// FUNCTION: 0x0043CE70
Fesl::AchievementGroupEntry::~AchievementGroupEntry()
{
}

namespace Fesl
{
// FUNCTION: 0x0043CEF0 Fesl::AchievementGroupEntry::`scalar deleting destructor'

} // namespace Fesl
// FUNCTION: 0x0043CF10
void Fesl::AchievementGroupEntry::UpdateEntry(const Fesl::AchievementDefinitionEntry *input)
{
    eastl::string key(input->key);
    DefinitionMap::iterator it = entries.find(key);
    if (it != entries.end())
    {
        Fesl::AchievementDefinitionEntry *owner = &it->second;
        *static_cast<Fesl::AttributedRecord *>(owner) = *input;
        owner->awardIndex = input->awardIndex;
        owner->count = input->count;
        owner->date = input->date;
    }
}

// FUNCTION: 0x0043D000
void Fesl::AchievementManagerImpl::UpsertEntry(const AchievementDefinitionEntry &entry)
{
    eastl::string key(entry.name);
    GroupMap::iterator it = groups.find(key);
    if (it != groups.end())
        it->second.UpdateEntry(&entry);
}

static __forceinline void backward(void **first, void **last, void **dest)
{
    int bytes = reinterpret_cast<char *>(last) - reinterpret_cast<char *>(first);
    memmove(dest - (last - first), first, bytes);
}

int Fesl::AchievementManagerImpl::vf30()
{
    return 0;
}

int Fesl::AchievementManagerImpl::vf2C()
{
    return error;
}

int Fesl::AchievementManagerImpl::vf28()
{
    return 0;
}

int Fesl::AchievementManagerImpl::vf24()
{
    return state;
}

void Fesl::AchievementManagerImpl::vf20(unsigned)
{
}

void Fesl::AchievementManagerImpl::vf1C()
{
}

void Fesl::AchievementManagerImpl::vf14()
{
}

void Fesl::AchievementManagerImpl::vf0C()
{
}

void Fesl::AchievementManagerImpl::vf08(int)
{
}

void Fesl::AchievementManagerImpl::Idle(int)
{
}

void *Fesl::AchievementManagerImpl::PrimarySlot4C()
{
    return &ownedAwards;
}

void *Fesl::AchievementManagerImpl::PrimarySlot40()
{
    return &ownedGrants;
}

namespace Fesl
{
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

// Processes achievement results and notifies the registered callbacks.
// FUNCTION: 0x0043D390
void AchievementManagerImpl::FUN_0043D390(TxnPacket *response, AchievementGrantList *list)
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
                AchievementGrant *award = list->Find(name);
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
            AchievementGrant *award = list->Find(achievement.name);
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

    list->~AchievementGrantList();
    Allocator::GetInstance()->vf08_Free(list, 2);
}

// Collects matching achievement records and dispatches a revoke request.
// FUNCTION: 0x0043D650
void AchievementManagerImpl::PrimarySlot58(const void *ownerPtr, const char **names, unsigned count)
{
    const AchievementService::Owner *owner = static_cast<const AchievementService::Owner *>(ownerPtr);
    AchievementGrantList *list =
        static_cast<AchievementGrantList *>(Allocator::GetInstance()->vf07_Allocate(sizeof(AchievementGrantList), 2));
    if (list)
        new (list) AchievementGrantList;
    for (unsigned i = 0; i < count; ++i)
    {
        AchievementGrant item;
        AchievementDefinitionEntry *entry = FindDefinition(groups, names[i]);
        if (entry)
        {
            CopyName(item.name, entry->key);
            CopyName(item.key, entry->name);
            if (owner)
                item.owner = *owner;
            list->values.push_back(item);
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
    typedef void (AchievementManagerImpl::*Completion)(TxnPacket *, AchievementGrantList *);
    Completion method = &AchievementManagerImpl::FUN_0043C940;
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    TransactorImpl *dispatcher = service->vf00();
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
    AchievementGrantList added, removed;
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
                AchievementAward *award = static_cast<AchievementAward *>(PrimarySlot34(group->name));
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
                AchievementGrant *achievement = static_cast<AchievementGrant *>(PrimarySlot2C(found->key));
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
        callbacks.Notify3(&AchievementManagerListener::OnAchievementListReceived, &added, code, &achievementResults);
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
        callbacks.Notify3(&AchievementManagerListener::vf30, static_cast<void *>(&changed), code,
                          static_cast<void *>(&awardResults));
    }
    if (static_cast<int>(deleted.values.size()) > 0)
    {
        FUN_0041E7B0('ACHI', 'EVND', 0);
        AchievementManagerImpl *manager = GetAchievementManager();
        int code = manager->TranslateError(0);
        callbacks.Notify3(&AchievementManagerListener::vf34, static_cast<void *>(&deleted), code,
                          static_cast<void *>(&awardResults));
    }
}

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

} // namespace Fesl

namespace
{
void EmitPairCopyCtor(DefinitionPair *dst, const DefinitionPair &src)
{
    new (dst) DefinitionPair(src);
    new (dst + 1) DefinitionPair(src);
}

} // namespace

namespace Fesl
{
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

// FUNCTION: 0x0043E500
void AchievementAward::FUN_0043E500(TxnPacket *input, int)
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
void AchievementAward::FUN_0043E640(TxnPacket *input, int)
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

} // namespace Fesl
// FUNCTION: 0x0043E780
int Fesl::AchievementManagerImpl::PrimarySlot14(char *data, int size)
{
    if (state == 3)
        return -105;
    PrimarySlot10();
    if (!data)
        return 0;
    int type;
    __int64 hash;
    sscanf(data, "%d;%I64d", &type, &hash);
    if (type == 3)
    {
        char *s = data + 0x80;
        if (FUN_00420BC0((short *)s, strlen(s)) != hash && type == 3)
            return -703;
        data[size - 1] = 0;
        char *p = strstr(s, "@");
        while (p)
        {
            *p = 0;
            int raw[30];
            Fesl::AchievementDefinitionEntry *d = (Fesl::AchievementDefinitionEntry *)raw;
            new (d) Fesl::AchievementDefinitionEntry();
            reinterpret_cast<FeslData *>(d)->SetField(type, s);
            UpsertEntry(*d);
            s = p + 1;
            p = strstr(s, "@");
            d->Fesl::AchievementDefinitionEntry::~AchievementDefinitionEntry();
        }
        return 0;
    }
    return -716;
}

namespace Fesl
{
const char *AchievementAward::GetName() const
{
    return name;
}

// Collects local achievement records and reports or submits the request.
// FUNCTION: 0x0043E900
void AchievementManagerImpl::PrimarySlot54(const AchievementService::Owner *owner, const char **names, unsigned count)
{
    AchievementGrantList *list =
        static_cast<AchievementGrantList *>(Allocator::GetInstance()->vf07_Allocate(sizeof(AchievementGrantList), 2));
    if (list)
        new (list) AchievementGrantList;
    for (unsigned i = 0; i < count; ++i)
    {
        AchievementGrant item;
        AchievementDefinitionEntry *entry = FindDefinition(groups, names[i]);
        if (entry)
        {
            CopyName(item.name, entry->key);
            CopyName(item.key, entry->name);
            if (owner)
                item.owner = *owner;
            list->values.push_back(item);
        }
    }
    AwardResults results;
    for (int i = 0; i < static_cast<int>(list->Count()); ++i)
    {
        AchievementGrant *selected = list->At(i);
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
                AchievementGrant *key = selected;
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
        typedef void (AchievementManagerListener::*Notify)(AchievementGrantList *, int, AwardResults *);
        Notify notify = &AchievementManagerListener::OnAchievementListReceived;
        ++callbacks.dispatchDepth;
        void **end = callbacks.entries.end();
        for (void **it = callbacks.entries.begin(); it != end; ++it)
            if (*it)
                (static_cast<AchievementManagerListener *>(*it)->*notify)(list, 0, &results);
        if (callbacks.extraEntry)
            (static_cast<AchievementManagerListener *>(callbacks.extraEntry)->*notify)(list, 0, &results);
        --callbacks.dispatchDepth;
        list->~AchievementGrantList();
        Allocator::GetInstance()->vf08_Free(list, 2);
        return;
    }
    else
    {
        TxnPacket request;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->SetAchievements(&request, owner, names, count, &client);
        typedef void (AchievementManagerImpl::*Completion)(TxnPacket *, AchievementGrantList *);
        Completion method = &AchievementManagerImpl::FUN_0043D390;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        TransactorImpl *dispatcher = service->vf00();
        dispatcher->SendWithCallback(&request, MemberCallback(this, method), list, 10000);
    }
}

} // namespace Fesl
// FUNCTION: 0x0043EE20 eastl::insertion_sort<eastl::ListIterator<Fesl::AchievementGroup, ...>>

// FUNCTION: 0x0043F110 eastl::ListBase<Fesl::AchievementGroup, eastl::allocator>::DoClear

// FUNCTION: 0x0043F250 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementGroupEntry>>::DoDestroyValues

// FUNCTION: 0x0043F290 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::DoRealloc

namespace Fesl
{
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
// FUNCTION: 0x0043F720
void Fesl::AchievementAward::vf24()
{
    index = vf0C();
    AchievementManagerImpl *mgr = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    AchievementGroupEntry *c = mgr->FindGroup(name);
    if (c)
    {
        if (index >= static_cast<int>(c->entries.size()) - 1)
        {
            TransactorImpl *p = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
            AchievementManagerImpl *l = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            p->QueueMemberError(l->TranslateError(-0x2c8), this, &AchievementAward::FUN_0043E500, 0);
            return;
        }
        AchievementDefinitionEntry *entry = c->GetEntryByIndex(index + 1);
        if (entry)
        {
            char buffer[256];
            TxnPacket fields(buffer, 256);
            const char *value = entry->key;
            AchievementManagerImpl *lookup = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
            AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
            typedef void(__thiscall * Submit)(AchievementService *, TxnPacket *, const AchievementService::Owner *,
                                              const char **, unsigned, const AchievementService::Source *);
            Submit *submit = reinterpret_cast<Submit *>(*reinterpret_cast<void **>(service)) + 10;
            (*submit)(service, &fields, &owner, &value, 1, lookup->GetClient());
            static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
                ->vf00()
                ->SendToMember(&fields, this, &AchievementAward::FUN_0043E500, 0, 10000);
            return;
        }
    }
    TransactorImpl *p = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
    AchievementManagerImpl *l = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    int status = l->TranslateError(-0x2ca);
    void (AchievementAward::*method)(TxnPacket *, int) = &AchievementAward::FUN_0043E500;
    TransactorImpl::QueueStatus queue = reinterpret_cast<TransactorImpl::QueueStatus>(&ErrorQueue::FUN_00420FF0);
    (p->errors.*queue)(status, MemberCallback(FUN_00437B40, this, &method, sizeof(method)), 0);
}

// Starts the operation and reports lookup or initialization failures.
// From src/ThirdParty_Fesl/0x0043F8F0_FUN_0043F8F0.cpp
// FUNCTION: 0x0043F8F0
void Fesl::AchievementAward::vf28()
{
    int result = vf0C();
    index = result;
    if (!result)
    {
        TransactorImpl *p = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
        int status = TranslateError(-713);
        void (AchievementAward::*method)(TxnPacket *, int) = &AchievementAward::FUN_0043E640;
        TransactorImpl::QueueStatus queue = reinterpret_cast<TransactorImpl::QueueStatus>(&ErrorQueue::FUN_00420FF0);
        (p->errors.*queue)(status, MemberCallback(FUN_00437B40, this, &method, sizeof(method)), 0);
        return;
    }
    if (result == -1)
    {
        QueueAwardFailure(this, -717);
        return;
    }
    AchievementManagerImpl *lookup0 = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    GroupMap::mapped_type *container = lookup0->FindGroup(name);
    if (container && SendAwardEntry(this, container->GetEntryByIndex(index)))
        return;
    QueueAwardFailure(this, -715);
}

// FUNCTION: 0x0043FAD0
void Fesl::AchievementGroupList::Sort(Compare p)
{
    if (p)
        DAT_00BF1E04 = p;
    eastl::insertion_sort(values.begin(), values.end(), FUN_0043CD40);
    DAT_00BF1E04 = reinterpret_cast<Compare>(FUN_004373A0);
}

namespace Fesl
{
unsigned AchievementAwardList::Count() const
{
    return values.size();
}

unsigned AchievementGroupList::Count() const
{
    return values.size();
}

unsigned AchievementHistoryList::Count() const
{
    return values.size();
}

unsigned AwardHistoryList::Count() const
{
    return values.size();
}

// FUNCTION: 0x0043FB10
inline unsigned AchievementGrantList::Count() const
{
    return values.size();
}

} // namespace Fesl

// Rebuilds the achievement groups from the current records.
// From src/ThirdParty_Fesl/0x0043FB30_FUN_0043FB30.cpp
// FUNCTION: 0x0043FB30
void Fesl::AchievementManagerImpl::RebuildGroupList()
{
    groupList.values.clear();
    for (GroupMap::iterator it = groups.begin(); it != groups.end(); ++it)
    {
        if (it->second.indexed != 1)
        {
            do
            {
                Fesl::AchievementGroup value;
                if (it->second.name == 0)
                    value.name[0] = 0;
                else
                    strncpy(value.name, it->second.name, 32);
                groupList.values.push_back(value);
            } while (false);
        }
    }
}

// FUNCTION: 0x0043FD20
void *Fesl::AchievementManagerImpl::PrimarySlot24()
{
    RebuildGroupList();
    return &groupList;
}

// Folded fixed_map<AchievementAward*, int, 50> helpers (0x00439420, 0x00438600).
typedef Fesl::AwardResultMapImpl<Fesl::AchievementAward>::Map IndexedAwardErrorMap;

template IndexedAwardErrorMap::fixed_map();

template void IndexedAwardErrorTree::DoNukeSubtree(IndexedAwardErrorTree::node_type *);

// FUNCTION: 0x0043FD30
void *Fesl::AchievementManagerImpl::PrimarySlot28(const char *s)
{
    if (s && *s)
    {
        if (static_cast<int>(groupList.Count()) <= 0)
            static_cast<AchievementManagerCallbacks *>(this)->RebuildGroupList();
        return groupList.Find(s);
    }
    return 0;
}

// FUNCTION: 0x0043FD80 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::operator=

// FUNCTION: 0x0043FEE0 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::DoInsertValue

// FUNCTION: 0x00440040 Fesl::AchievementGroupList::`scalar deleting destructor'

// FUNCTION: 0x00440070
Fesl::AchievementManagerImpl::AchievementManagerImpl(ServiceHubImpl *hub)
{
    unk3C = hub;
    lastStatus = 0;
    unk40 = 0;
    unk44 = 0;
    error = 0;
    state = 1;
    DAT_00C1DA20->AddStateListener(this);
    DAT_00C1D9E4->AddIdleListener(this);
}

// FUNCTION: 0x00440240
inline void Fesl::AchievementManagerImpl::RemoveListener(AchievementManagerListener *listener)
{
    void **p = callbacks.entries.begin();
    void **end = callbacks.entries.end();
    if (p == end)
        return;
    do
    {
        if (*p == listener)
        {
            *p = 0;
            return;
        }
        ++p;
    } while (p != end);
}

// FUNCTION: 0x00440270
inline void Fesl::AchievementManagerImpl::PrimarySlot10()
{
    FUN_00437C20(0);
}

namespace Fesl
{
AchievementAward *AchievementAwardList::Find(const char *name)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<AchievementAward>::iterator it = values.begin(); it != values.end(); ++it)
    {
        if (strcmp(name, it->GetName()) == 0)
            return &*it;
    }
    return 0;
}

AchievementAward *AchievementAwardList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AchievementAward>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

AchievementGroup *AchievementGroupList::Find(const char *name)
{
    if (!name || !*name)
        return 0;
    for (eastl::list<AchievementGroup>::iterator it = values.begin(); it != values.end(); ++it)
    {
        if (strcmp(name, it->GetName()) == 0)
            return &*it;
    }
    return 0;
}

AchievementGroup *AchievementGroupList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AchievementGroup>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

AchievementHistoryEntry *AchievementHistoryList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AchievementHistoryEntry>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

AwardHistoryRecord *AwardHistoryList::At(int index)
{
    if (index >= 0 && (unsigned)index < values.size())
    {
        eastl::list<AwardHistoryRecord>::iterator it = values.begin();
        if (index > 0)
        {
            int n = index;
            do
                ++it;
            while (--n);
        }
        return &*it;
    }
    return 0;
}

} // namespace Fesl
// FUNCTION: 0x00440280 eastl::vector<void *,eastl::fixed_vector_allocator<4,8,4,0,1,eastl::allocator> >::DoInsertValue

// Registers an entry once, reusing a vacant slot when no dispatch is active.
// FUNCTION: 0x00440390
void Fesl::ListenerList::Add(void *value)
{
    void *const entry = value;
    void **slot = entries.begin();
    void **cursor = entries.end();
    while (slot != cursor)
    {
        if (*slot == entry)
            return;
        ++slot;
    }

    InlinePtrVector *array = &entries;
    if (!dispatchDepth)
    {
        void **end = cursor;
        // HACK(0x00440390): both arms are the same and are merged after register allocation, so the test on
        // `cursor` emits nothing. It keeps the old `cursor` (edx) live past `end = cursor`, so `end` cannot share
        // edx and takes ecx: the exe's `mov ecx,edx` before the loop. Reusing `cursor` as the scan cursor keeps
        // the copy from being propagated away.
        if (cursor) // HACK(0x00440390): phantom test
            cursor = array->begin();
        else // HACK(0x00440390): identical arm
            cursor = array->begin();
        for (; cursor != end; ++cursor)
        {
            if (!*cursor)
            {
                *cursor = entry;
                return;
            }
        }
    }

    array->push_back(value);
}

// FUNCTION: 0x00440400
inline void Fesl::AchievementManagerImpl::AddListener(AchievementManagerListener *listener)
{
    callbacks.Add(listener);
}

// FUNCTION: 0x00440410
inline void Fesl::AchievementManagerImpl::PrimarySlot44()
{
    ownedGrants.values.clear();
}

// FUNCTION: 0x00440430
inline void Fesl::AchievementManagerImpl::PrimarySlot50()
{
    ownedAwards.values.clear();
}

// From src/ThirdParty_Fesl/0x00440450_FUN_00440450.cpp
// FUNCTION: 0x00440450
Fesl::AchievementManagerImpl::~AchievementManagerImpl()
{
    DAT_00C1D9E4->RemoveListener(this);
    DAT_00C1DA20->RemoveStateListener(this);
    lastStatus = 0;
    unk3C = 0;
    unk40 = 0;
}

// FUNCTION: 0x004405D0
Fesl::AchievementManagerImpl *FUN_004405D0(ServiceHubImpl *hub)
{
    void *p = FUN_0041E210(sizeof(Fesl::AchievementManagerImpl));
    if (p != 0)
        return new (p) Fesl::AchievementManagerImpl(hub);
    return 0;
}

// FUNCTION: 0x00440600
void Fesl::AchievementManagerImpl::FUN_00440600(const char ***out, int *count)
{
    RebuildGroupList();
    FUN_0043B6F0();
    *count = static_cast<int>(groups.size());
    const char **result =
        static_cast<const char **>(Allocator::GetInstance()->vf07_Allocate(*count * sizeof(const char *), 2));
    int i = 0;
    for (; i < static_cast<int>(groupList.Count()); ++i)
        result[i] = groupList.At(i)->GetName();
    int j = 0;
    for (; j < static_cast<int>(awards.Count()); ++j)
        result[i + j] = awards.At(j)->GetName();
    *out = result;
}

// FUNCTION: 0x004406F0 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementDefinitionEntry>>::insert

// FUNCTION: 0x00440760
inline Fesl::AchievementGroupEntry::AchievementGroupEntry(const AchievementGroupEntry &other) : AttributedRecord(other)
{
    indexed = other.indexed;
    entries = other.entries;
}

// FUNCTION: 0x004407C0
void Fesl::AchievementGroupEntry::PruneInactiveEntries()
{
    EntryPair *p = entries.begin();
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

// FUNCTION: 0x00440880 Fesl::AchievementManagerImpl::`scalar deleting destructor'

// FUNCTION: 0x004408B0
template <> eastl::pair<DefinitionIterator, bool> DefinitionMap::insert(const DefinitionPair &value)
{
    const DefinitionIterator last = mpEnd;
    const DefinitionIterator it = eastl::lower_bound(mpBegin, last, value.first, mValueCompare);
    if (it != last && !mValueCompare(value.first, *it))
        return eastl::pair<DefinitionIterator, bool>(it, false);
    return eastl::pair<DefinitionIterator, bool>(base_type::insert(it, value), true);
}

// FUNCTION: 0x00440910 eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry>::pair

// FUNCTION: 0x00440950 eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry>::operator=

// FUNCTION: 0x004409A0 eastl::uninitialized_copy_impl<eastl::generic_iterator<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *,void>,eastl::generic_iterator<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *,void> >

// FUNCTION: 0x00440A60 eastl::copy_impl<0,std::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *,eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *>
template <>
template <>
GroupPair *eastl::copy_impl<false, EASTL_ITC_NS::random_access_iterator_tag>::do_copy(GroupPair *src, GroupPair *srcEnd,
                                                                                      GroupPair *dst)
{
    if (src != srcEnd)
    {
        int *d = &dst->second.indexed;
        int *s = &src->second.indexed;
        do
        {
            if (src != dst)
                dst->first.assign(src->first.begin(), reinterpret_cast<const char *>(s[-0x12]));
            *reinterpret_cast<Fesl::AttributedRecord *>(d - 15) =
                *reinterpret_cast<const Fesl::AttributedRecord *>(s - 15);
            *d = *s;
            *reinterpret_cast<DefinitionVector *>(d + 1) = *reinterpret_cast<const DefinitionVector *>(s + 1);
            *reinterpret_cast<char *>(d + 5) = *reinterpret_cast<const char *>(s + 5);
            ++dst;
            ++src;
            d += 25;
            s += 25;
        } while (src != srcEnd);
    }
    return dst;
}

// FUNCTION: 0x00440AD0 eastl::copy_backward_impl<0,std::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *,eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *>

namespace Fesl
{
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
        AchievementGrant award;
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

} // namespace Fesl
// From src/ThirdParty_Fesl/0x00440D80_FUN_00440D80.cpp
// FUNCTION: 0x00440D80
void Fesl::AchievementGroupEntry::InsertEntry(const AchievementDefinitionEntry &value)
{
    eastl::string key(value.key);
    entries.insert(DefinitionMap::value_type(key, value));
}

// FUNCTION: 0x00440E60 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementGroupEntry>>::DoInsertValue

// FUNCTION: 0x00440FA0 eastl::vector<eastl::pair<eastl::basic_string<char>, Fesl::AchievementGroupEntry>>::insert

// FUNCTION: 0x00441010
void __fastcall FUN_00441010(Fesl::AchievementManagerImpl *s)
{
    GroupVector::iterator p = s->groups.begin();
    GroupVector::iterator end = s->groups.end();
    for (; p != end; ++p)
        p->second.PruneInactiveEntries();
    p = s->groups.begin();
    while (p != s->groups.end())
    {
        if (p->second.entries.size() == 0)
            p = static_cast<GroupVector &>(s->groups).erase(p);
        else
            ++p;
    }
}

// Inserts a group only when its key is absent.
// FUNCTION: 0x004410D0
template <> GroupMap::insert_return_type GroupMap::insert(const value_type &value)
{
    iterator last;
    iterator node;
    {
        GroupMap *__restrict range = this;
        last = range->end();
        node = eastl::lower_bound(range->begin(), last, value.first, mValueCompare);
    }
    if (node != last && !mValueCompare(value, *node))
        return insert_return_type(node, false);
    return insert_return_type(base_type::insert(node, value), true);
}

// Uses the hint when it keeps the groups ordered, otherwise finds the insertion position.
// FUNCTION: 0x00441130
template <> GroupIterator GroupMap::insert(const_iterator position, const value_type &value)
{
    if ((position != end() && !mValueCompare(value, *position)) ||
        (position != begin() && !mValueCompare(*(position - 1), value)))
    {
        insert_return_type result = insert(value);
        return result.first;
    }
    return base_type::insert(const_cast<iterator>(position), value);
}

// From src/ThirdParty_Fesl/0x004411A0_FUN_004411A0.cpp
// FUNCTION: 0x004411A0
void Fesl::AchievementManagerImpl::vf18()
{
    ownedGrants.values.clear();
    ownedAwards.values.clear();
    groupList.values.clear();
    granted.values.clear();
    awards.values.clear();
    names.clear();
    dates.clear();
    TransactorImpl *ctx = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00();
    if (ctx)
        ctx->CancelByOwner(this);
    FUN_00441010(this);
    state = 2;
}

// Finds or inserts an achievement group by its key.
// FUNCTION: 0x00441250 eastl::vector_map<eastl::basic_string<char>, Fesl::AchievementGroupEntry>::operator[]
template <> GroupMap::mapped_type &GroupMap::operator[](const key_type &key)
{
    iterator last;
    iterator pos;
    {
        GroupMap *__restrict range = this;
        last = range->end();
        pos = eastl::lower_bound(range->begin(), last, key, mValueCompare);
    }
    if (pos == last || mValueCompare(key, *pos))
        pos = insert(pos, value_type(key, mapped_type()));
    return pos->second;
}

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

// Finds or inserts the achievement group and applies the entry to it.
// FUNCTION: 0x00441330
void Fesl::AchievementManagerImpl::FUN_00441330(const AchievementDefinitionEntry &entry)
{
    ApplyGroupEntry(this, entry, eastl::allocator("EASTL basic_string"));
}

namespace Fesl
{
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
            unsigned char *cursor = fields->GetPrefix();
            while (fields->ReadNextField(&cursor, iter.field, sizeof(iter.field)))
            {
                fields->GetStringField(iter.field, value, sizeof(value));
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
        service->vf00()->SendRequest(&request, this, callback, 0, 10000);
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
#pragma pointers_to_members(full_generality, multiple_inheritance)

// FUNCTION: 0x00441B90
void Fesl::AchievementManagerImpl::FUN_00441B90(TxnPacket *input, int unused)
{
    if (!input->HasError())
    {
        NextChunkReader iter(input);
        AchievementGroupDefinition info;
        char attribute[32];
        char value[32];
        while (iter.ReadNextGroupDef(&info))
        {
            Fesl::GroupMap::mapped_type *lookup = &groups[eastl::string(info.name)];
            strncpy(lookup->name, info.name, 32);
            TagFieldReader *reader = &info.fields;
            unsigned char *cursor = reader->GetPrefix();
            while (reader->ReadNextField(&cursor, value, 32))
                lookup->SetAttribute(value, attribute);
            lookup->GetAttribute(DAT_00BF1E14, attribute, 32);
            eastl::string text(attribute);
            names.push_front(text);
            lookup->displayName = &names.front();
        }
        int count = 0;
        const char **out = 0;
        FUN_00440600(&out, &count);
        TxnPacket fields;
        AchievementService *firstService = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        firstService->GetAchievementDefinitionsByGroup(&fields, out, count, 0);
        TransactorImpl::DefinitionCallback callback = &AchievementManagerImpl::FUN_00441450;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->vf00()->SendRequest(&fields, this, callback, 0, 10000);
        Allocator::GetInstance()->vf08_Free(out, 2);
    }
    else
    {
        state = 5;
        unsigned code = input->GetStatus();
        AchievementManagerImpl *errors = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        error = errors->TranslateError(code);
    }
}

namespace Fesl
{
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

} // namespace Fesl
// FUNCTION: 0x00441FE0
void Fesl::AchievementManagerImpl::FUN_00441FE0()
{
    char buffer[128];
    TxnPacket fields(buffer, 128);
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->GetAchievementGroupDefinitions(&fields, 0, 0, 0);
    void (AchievementManagerImpl::*m)(TxnPacket *, int) = &AchievementManagerImpl::FUN_00441B90;
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    TransactorImpl *req = service->vf00();
    req->SendWithCallback(&fields, MemberCallback(this, m), 0, 10000);
}

extern const char *DAT_00BF1E14;

extern const char *DAT_00BF1088;

namespace Fesl
{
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

extern LegacyCommand g_achiCmdAchievementStatusChange;

} // namespace Fesl
static __forceinline void RegisterStatusHandler(Fesl::Transactor *t,
                                                void (Fesl::Transactor::*)(Fesl::HandlerKey *, const int *, int),
                                                Fesl::LegacyCommand *cmd, const Fesl::MemberCallback &cb)
{
    t->RegisterHandler(reinterpret_cast<Fesl::HandlerKey *>(cmd), reinterpret_cast<const int *>(&cb), 0);
}

struct UserEntryAccessor
{
    virtual void v0();
    virtual void v1();
    virtual __int64 GetId();
};

// FUNCTION: 0x004420E0
void Fesl::AchievementManagerImpl::vf10()
{
    {
        typedef void (AchievementManagerImpl::*CallbackMethod)(TxnPacket *, int);
        CallbackMethod m = &AchievementManagerImpl::FUN_0043DA00;
        Transactor *request = static_cast<AchievementService *>(unk3C->GetService1())->vf00();
        {
            MemberCallback cb(this, m);
            RegisterStatusHandler(request, &Transactor::RegisterHandler, &g_achiCmdAchievementStatusChange, cb);
        }
        const char **data;
        unsigned size = 0;
        CollectOfflineGroupNames(&data, &size);
        unsigned length = size;
        if (length > 0)
        {
            TxnPacket fields;
            AchievementService::Owner key;
            key.id = static_cast<UserEntryAccessor *>(
                         static_cast<UserManager *>(DAT_00C1D9E4->GetManager5())->GetCurrentUser())
                         ->GetId();
            key.type = 1;
            AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
            service->SynchAchievements(&fields, &key, data, length);
            static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
                ->vf00()
                ->SendRequest(&fields, this, &AchievementManagerImpl::FUN_00442090, 0, 10000);
            Allocator::GetInstance()->vf08_Free(data, 2);
            return;
        }
    }
    FUN_00441FE0();
}
