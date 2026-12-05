// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>
#include <EASTL/sort.h>
#include <new>
#include <string.h>

typedef eastl::list<Fesl::AchievementHistoryEntry> HistoryEntryList;

typedef eastl::list<Fesl::AwardHistoryRecord> AwardHistoryRecordList;

typedef eastl::list<Fesl::AchievementGrant> GrantList;

typedef eastl::list<Fesl::AchievementAward> AwardList;

typedef eastl::list<Fesl::AchievementGroup> GroupList;

typedef bool(__cdecl *HistoryOrder)(Fesl::AchievementHistoryEntry, Fesl::AchievementHistoryEntry);

typedef bool(__cdecl *RecordOrder)(Fesl::AwardHistoryRecord, Fesl::AwardHistoryRecord);

typedef bool(__cdecl *GrantOrder)(Fesl::AchievementGrant, Fesl::AchievementGrant);

typedef bool(__cdecl *GroupOrder)(Fesl::AchievementGroup, Fesl::AchievementGroup);

template <> void eastl::ListBase<Fesl::AchievementHistoryEntry, eastl::allocator>::DoClear();

template <> void eastl::ListBase<Fesl::AwardHistoryRecord, eastl::allocator>::DoClear();

template <> HistoryEntryList &HistoryEntryList::operator=(const HistoryEntryList &);

template <> AwardHistoryRecordList &AwardHistoryRecordList::operator=(const AwardHistoryRecordList &);

template <> void eastl::insertion_sort(HistoryEntryList::iterator, HistoryEntryList::iterator, HistoryOrder);

template <> void eastl::insertion_sort(AwardHistoryRecordList::iterator, AwardHistoryRecordList::iterator, RecordOrder);

template <> void eastl::insertion_sort(GrantList::iterator, GrantList::iterator, GrantOrder);

template <> void eastl::insertion_sort(GroupList::iterator, GroupList::iterator, GroupOrder);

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

static __forceinline void NotifyHistoryResult(void *self, unsigned status)
{
    Fesl::AchievementManagerImpl *service = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    unsigned code = service->TranslateError(status);
    Fesl::AchievementManagerImpl *notify = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    notify->callbacks.Notify2(
        (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf0C), (int)self, code);
}

struct HistoryLinks
{
    HistoryLinks *next;
    HistoryLinks *prev;
};

struct FeslHistoryNode
{
    HistoryLinks links;
    Fesl::AchievementHistoryEntry value;
};

struct RawHistoryList
{
    HistoryLinks head;
    Fesl::ContainerAllocator allocator;
};

template <class T> static __forceinline void CopyEntryCount(int &out, T *entry)
{
    if (entry)
        out = entry->count;
}

static __forceinline TransactorImpl *Transactions()
{
    Fesl::AchievementService *service = static_cast<Fesl::AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? service->vf00() : 0;
}

typedef void (Fesl::AchievementGrant::*AwardCompletion)(Fesl::TxnPacket *, int);

static __forceinline Fesl::MemberCallback AwardCallback(Fesl::AchievementGrant *award, AwardCompletion method)
{
    Fesl::MemberCallback callback;
    callback.Init(::FUN_00437B40, award, &method, sizeof(method));
    return callback;
}

typedef bool (ErrorQueue::*QueueCallback)(int code, Fesl::MemberCallback callback, unsigned context);

typedef void (Fesl::AchievementGroup::*GroupCompletion)(Fesl::TxnPacket *, int);

static __forceinline Fesl::MemberCallback GroupCallback(Fesl::AchievementGroup *group, GroupCompletion method)
{
    Fesl::MemberCallback callback;
    callback.Init(::FUN_00437B40, group, &method, sizeof(method));
    return callback;
}

// FUNCTION: 0x00436EC0
void Fesl::AchievementGrant::SetOwner(const AchievementService::Owner *src)
{
    if (src != 0)
    {
        owner = *src;
    }
}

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

// FUNCTION: 0x00437150
void Fesl::AchievementGroup::vf1C()
{
    for (int i = 0; i < (int)awards.Count(); ++i)
        awards.At(i)->vf2C();
}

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
            RawHistoryList *list = reinterpret_cast<RawHistoryList *>(&history.values);
            Fesl::ContainerAllocator *allocator = &list->allocator;
            do
            {
                Fesl::AchievementHistoryEntry entry(&record);
                FeslHistoryNode *node = static_cast<FeslHistoryNode *>(allocator->Allocate(sizeof(FeslHistoryNode), 0));
                if (&node->value)
                    new (&node->value) Fesl::AchievementHistoryEntry(entry);

                node->links.next = &list->head;
                node->links.prev = list->head.prev;
                list->head.prev->next = &node->links;
                list->head.prev = &node->links;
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

// FUNCTION: 0x004392B0 Fesl::AchievementAward::~AchievementAward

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

// FUNCTION: 0x0043A470
void Fesl::AchievementAward::SetIndex(int value)
{
    AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    AchievementGroupEntry *result = service->FindGroup(name);
    if (value >= 0 && value < static_cast<int>(result->entries.size()))
        index = value;
}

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

// FUNCTION: 0x0043AED0
void Fesl::AchievementGrantList::Sort(Compare compare)
{
    if (compare)
        PTR_FUN_00BF1E00 = compare;
    eastl::insertion_sort(values.begin(), values.end(), FUN_004395A0);
    PTR_FUN_00BF1E00 = ::FUN_004372D0;
}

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

// FUNCTION: 0x0043FAD0
void Fesl::AchievementGroupList::Sort(Compare p)
{
    if (p)
        DAT_00BF1E04 = p;
    eastl::insertion_sort(values.begin(), values.end(), FUN_0043CD40);
    DAT_00BF1E04 = reinterpret_cast<Compare>(FUN_004373A0);
}
