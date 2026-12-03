// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/ExceptionListReader.h"
#include "ServiceHubImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/MemberCallback.h"
#include "TransactorImpl.h"
#include <string.h>

int FUN_0041E7B0(int type, int key, const char *text);

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

namespace Fesl
{
// The definition record's destructors are inline here (the record units expand them; vf30 also calls the
// out-of-line copy 0x00439BC0 this unit emits).
inline AchievementDefinitionEntry::~AchievementDefinitionEntry()
{
}

inline AttributedRecord::~AttributedRecord()
{
}

static __forceinline AchievementManagerImpl *GetAchievementManager()
{
    return static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
}

// Whether the connection manager reports state 5 or 4 (asked anew each time).
static __forceinline bool IsOnline()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4);
}

typedef void (AchievementManagerListener::*AwardMethod)(void *, int);

// The dispatcher stores the x86 virtual member thunk as a single function pointer.
static __forceinline ListenerList::Callback2 AwardCallback(AwardMethod callback)
{
    typedef char SingleWordMethod[sizeof(AwardMethod) == sizeof(ListenerList::Callback2) ? 1 : -1];
    ListenerList::Callback2 dispatch;
    memcpy(&dispatch, &callback, sizeof(dispatch));
    return dispatch;
}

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
        notify->callbacks.Notify2(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                  reinterpret_cast<int>(this), result);
    }
    else
    {
        if (input->GetStatus() == 0x4a4c)
        {
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->TranslateError(-710);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                      reinterpret_cast<int>(this), result);
        }
        else
        {
            int error = status;
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->TranslateError(error);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                      reinterpret_cast<int>(this), result);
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
        notify->callbacks.Notify2(AwardCallback(&AchievementManagerListener::OnAwardRemoved),
                                  reinterpret_cast<int>(this), result);
    }
    else
    {
        if (input->GetStatus() == 0x4a4d)
        {
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->TranslateError(-711);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(AwardCallback(&AchievementManagerListener::OnAwardRemoved),
                                      reinterpret_cast<int>(this), result);
        }
        else
        {
            int error = status;
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->TranslateError(error);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(AwardCallback(&AchievementManagerListener::OnAwardRemoved),
                                      reinterpret_cast<int>(this), result);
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
                TransactorImpl *transactor = reinterpret_cast<TransactorImpl *>(
                    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
                transactor->QueueMemberError(GetAchievementManager()->TranslateError(error), this,
                                             &AchievementGrant::FUN_0043E110, 0);
                return;
            }
        }
        unsigned char buffer[0x100];
        TxnPacket request(buffer, 0x100);
        const char *names = name;
        AchievementManagerImpl *manager = GetAchievementManager();
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->SetAchievements(&request, &owner, &names, 1, manager->GetClient());
        reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
            ->SendToMember(&request, this, &AchievementGrant::FUN_0043E110, 0, 10000);
    }
    else if (definition.binary)
    {
        int error = FUN_0043E0C0(&definition);
        if (error || definition.points == -1)
        {
            int result = GetAchievementManager()->TranslateError(error);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.Notify2(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                      reinterpret_cast<int>(this), result);
            return;
        }
    }
    else
    {
        int result = GetAchievementManager()->TranslateError(-707);
        AchievementManagerImpl *notify = GetAchievementManager();
        notify->callbacks.Notify2(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                  reinterpret_cast<int>(this), result);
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
        notify->callbacks.Notify2(AwardCallback(&AchievementManagerListener::OnAwardRemoved),
                                  reinterpret_cast<int>(this), result);
        return;
    }
    if (!HasDate())
    {
        TransactorImpl *transactor =
            reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
        transactor->QueueMemberError(GetAchievementManager()->TranslateError(-717), this,
                                     &AchievementGrant::FUN_0043E340, 0);
        return;
    }
    unsigned char buffer[0x100];
    TxnPacket request(buffer, 0x100);
    const char *names = name;
    AchievementManagerImpl *manager = GetAchievementManager();
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->UnsetAchievements(&request, &owner, &names, 1, manager->GetClient());
    reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
        ->SendToMember(&request, this, &AchievementGrant::FUN_0043E340, 0, 10000);
}
// The definition record's implicit destructor: vf30 calls its out-of-line copy on its early returns.
// FUNCTION: 0x00439BC0 Fesl::AchievementDefinitionEntry::~AchievementDefinitionEntry
} // namespace Fesl

// FUNCTION: 0x00438420 QueueMemberError
template void TransactorImpl::QueueMemberError<Fesl::AchievementGrant>(
    int, Fesl::AchievementGrant *, void (Fesl::AchievementGrant::*)(Fesl::TxnPacket *, int), unsigned);

// FUNCTION: 0x00438470 SendToMember
template void TransactorImpl::SendToMember<Fesl::AchievementGrant>(Fesl::TxnPacket *, Fesl::AchievementGrant *,
                                                                   void (Fesl::AchievementGrant::*)(Fesl::TxnPacket *,
                                                                                                    int),
                                                                   void *, unsigned);
