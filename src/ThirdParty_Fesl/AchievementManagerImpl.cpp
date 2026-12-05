// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include "Fesl/AchievementGroupDefinition.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_004371B0.h"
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

typedef Fesl::GroupMap GroupMap;

template <> bool eastl::operator<(const eastl::string &, const eastl::string &);

template <>
GroupMap::iterator eastl::lower_bound(GroupMap::iterator, GroupMap::iterator, const eastl::string &,
                                      GroupMap::value_compare);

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

template <> int &ErrorMapBase::operator[](Fesl::AchievementGrant *const &key);

typedef eastl::vector<eastl::string> StringVector;

template <> void StringVector::DoInsertValue(StringVector::iterator, const eastl::string &);

template <> void StringVector::DoDestroyValues(StringVector::pointer, StringVector::pointer);

template <> void eastl::ListBase<Fesl::AchievementGrant, eastl::allocator>::DoClear();

template <> void eastl::ListBase<Fesl::AchievementAward, eastl::allocator>::DoClear();

template <> void eastl::ListBase<Fesl::AchievementGroup, eastl::allocator>::DoClear();

typedef Fesl::GroupMap::base_type GroupVector;

typedef GroupVector::value_type GroupPair;

template <>
template <>
GroupPair *eastl::copy_impl<false, std::random_access_iterator_tag>::do_copy(GroupPair *, GroupPair *, GroupPair *);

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

template <class Entries>
static __forceinline void AppendEntriesLoop(Fesl::GroupMap::iterator cursor, Entries *, char *out, int *storage)
{
    typename Entries::iterator entry = cursor->second.entries.begin();
    typename Entries::iterator endEntry = cursor->second.entries.end();
    typename Entries::iterator cursorEntry = entry;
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

template <class Entries>
static __forceinline void CountEntriesLoop(Fesl::GroupMap::const_iterator cursor, const Entries *, int &n)
{
    typename Entries::const_iterator it = cursor->second.entries.begin();
    typename Entries::const_iterator end = cursor->second.entries.end();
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

} // namespace Fesl
// FUNCTION: 0x00439C00
Fesl::AchievementGroupEntry *Fesl::AchievementManagerImpl::FindGroup(const char *group)
{
    eastl::string key(group);
    GroupMap::iterator it = groups.find(key);
    if (it == groups.end())
        return 0;
    return &it->second;
}

// FUNCTION: 0x00439F80 eastl::rbtree<Fesl::AchievementGrant *,eastl::pair<Fesl::AchievementGrant * const,int>,eastl::less<Fesl::AchievementGrant *>,eastl::fixed_node_pool<24,50,4,0,1,eastl::allocator>,eastl::use_first<eastl::pair<Fesl::AchievementGrant * const,int> >,1,1>::DoInsertValue
template eastl::pair<ErrorTree::iterator, bool> ErrorTree::DoInsertValue(const ErrorTree::value_type &value,
                                                                         eastl::true_type);

// FUNCTION: 0x0043A010 Fesl::AwardResultMapImpl<Fesl::AchievementGrant>::`scalar deleting destructor'

namespace Fesl
{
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

typedef Fesl::AwardResultMapImpl<Fesl::AchievementGrant> AwardResults;

extern template void Fesl::ListenerList::Notify1<Fesl::AchievementManagerListener>(
    void (Fesl::AchievementManagerListener::*)(int), int);

extern const char *DAT_00BF1E14;

void *FUN_0041E210(size_t);

struct FeslData
{
    void SetField(int, char *);
};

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
            mpEnd = reinterpret_cast<char *>(&eastl::gEmptyString);
            mpCapacity = reinterpret_cast<char *>(&eastl::gEmptyString) + 1;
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

// Folded virtual methods on Fesl::AchievementManagerImpl.
int Fesl::AchievementManagerImpl::GetStatus() const
{
    return lastStatus;
}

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

struct AchievementManagerCallbacks : Fesl::AchievementManagerImpl
{
    void FUN_0043BBD0(Fesl::TxnPacket *, int);
};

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

// FUNCTION: 0x0043D000
void Fesl::AchievementManagerImpl::UpsertEntry(const AchievementDefinitionEntry &entry)
{
    eastl::string key(entry.name);
    GroupMap::iterator it = groups.find(key);
    if (it != groups.end())
        it->second.UpdateEntry(&entry);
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
// FUNCTION: 0x0043FD20
void *Fesl::AchievementManagerImpl::PrimarySlot24()
{
    RebuildGroupList();
    return &groupList;
}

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
void Fesl::AchievementManagerImpl::RemoveListener(AchievementManagerListener *listener)
{
    void **p = callbacks.entries.first;
    void **end = callbacks.entries.last;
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
void Fesl::AchievementManagerImpl::PrimarySlot10()
{
    FUN_00437C20(0);
}

// FUNCTION: 0x00440280
void Fesl::InlinePtrVector::Insert(void **pos, void *const &value)
{
    void **curLast = last;
    if (curLast != limit)
    {
        void *const *source = &value;
        if (&value >= pos && &value < curLast)
            source = &value + 1;
        if (curLast)
            *curLast = curLast[-1];
        backward(pos, last - 1, last);
        *pos = *source;
        ++last;
    }
    else
    {
        int count = curLast - first;
        int capacity;
        if (count != 0)
            capacity = count + count;
        else
            capacity = 1;
        void **dst = capacity ? static_cast<void **>(
                                    reinterpret_cast<Fesl::ContainerAllocator *>(&allocator)->Allocate(capacity * 4, 0))
                              : 0;
        int n = reinterpret_cast<char *>(pos) - reinterpret_cast<char *>(first);
        void **p = reinterpret_cast<void **>(memmove(dst, first, n)) + (n >> 2);
        if (p)
            *p = value;
        n = reinterpret_cast<char *>(last) - reinterpret_cast<char *>(pos);
        void **finish = reinterpret_cast<void **>(memmove(p + 1, pos, n)) + (n >> 2);
        if (first)
            allocator.Release(first, limit);
        first = dst;
        last = finish;
        limit = dst + capacity;
    }
}

// FUNCTION: 0x00440400
void Fesl::AchievementManagerImpl::AddListener(AchievementManagerListener *listener)
{
    callbacks.Add(listener);
}

// FUNCTION: 0x00440410
void Fesl::AchievementManagerImpl::PrimarySlot44()
{
    ownedGrants.values.clear();
}

// FUNCTION: 0x00440430
void Fesl::AchievementManagerImpl::PrimarySlot50()
{
    ownedAwards.values.clear();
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

// FUNCTION: 0x00440880 Fesl::AchievementManagerImpl::`scalar deleting destructor'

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

// Finds or inserts the achievement group and applies the entry to it.
// FUNCTION: 0x00441330
void Fesl::AchievementManagerImpl::FUN_00441330(const AchievementDefinitionEntry &entry)
{
    ApplyGroupEntry(this, entry, eastl::allocator("EASTL basic_string"));
}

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

namespace Fesl
{
extern LegacyCommand g_achiCmdAchievementStatusChange;

} // namespace Fesl
template <class Key>
static __forceinline void RegisterStatusHandler(Fesl::Transactor *t,
                                                void (Fesl::Transactor::*)(Key *, const int *, int),
                                                Fesl::LegacyCommand *cmd, const Fesl::MemberCallback &cb)
{
    t->RegisterHandler(reinterpret_cast<Key *>(cmd), reinterpret_cast<const int *>(&cb), 0);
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
