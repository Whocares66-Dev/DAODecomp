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
inline FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0()
{
}

inline FeslUnknown_00439950::~FeslUnknown_00439950()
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

// FUNCTION: 0x00439020
Collection<FeslUnknown_00437920> *FeslUnknown_00436F30::vf28()
{
    return &history;
}

// The award definition's attribute (looked up by group and name).
// FUNCTION: 0x0043A050
bool FeslUnknown_00436F30::vf0C(char *attribute, char *out, unsigned size)
{
    FeslUnknown_0043C330 *group = GetAchievementManager()->FUN_00439C00(key);
    if (group)
    {
        FeslUnknown_0043C3A0 *definition = group->FUN_00439AD0(name);
        if (definition)
            return definition->FUN_00439950(attribute, out, size);
    }
    return false;
}

// FUNCTION: 0x0043A090
bool FeslUnknown_00436F30::vf14()
{
    FeslUnknown_0043C330 *group = GetAchievementManager()->FUN_00439C00(key);
    if (group)
    {
        FeslUnknown_0043C3A0 *definition = group->FUN_00439AD0(name);
        if (definition)
            return definition->unk74;
    }
    return false;
}

// Online: the definition's date for an offline-granted award, else the award's own.
// FUNCTION: 0x0043A140
const FeslDateTime *FeslUnknown_00436F30::GetDate()
{
    if (!IsOnline())
        return 0;
    if (FUN_00436F30())
    {
        FeslUnknown_0043C330 *group = GetAchievementManager()->FUN_00439C00(key);
        if (!group)
            return 0;
        FeslUnknown_0043C3A0 *definition = group->FUN_00439AD0(name);
        if (!definition)
            return 0;
        return &definition->date;
    }
    return &date;
}

// FUNCTION: 0x0043E0C0
int FeslUnknown_00436F30::FUN_0043E0C0(FeslUnknown_0043C3A0 *definition)
{
    if (definition->unk74)
    {
        if (!definition->unk64)
        {
            definition->unk64 = 1;
            GetAchievementManager()->FUN_0043D000(*definition);
            return 0;
        }
        return -712;
    }
    return -710;
}

// Updates the granted achievement's count and date, then notifies listeners.
// FUNCTION: 0x0043E110
void FeslUnknown_00436F30::FUN_0043E110(TxnPacket *input, int)
{
    int result;
    int status = input->GetStatus();
    ExceptionListReader exceptions;
    exceptions.index = 0;
    exceptions.owner = input;
    char nameBuffer[32];
    while (!status && exceptions.FUN_004223B0(nameBuffer, sizeof(nameBuffer), &status))
    {
    }
    if (!status)
    {
        AchievementManagerImpl *manager = GetAchievementManager();
        FeslUnknown_0043C330 *group = manager->FUN_00439C00(key);
        const FeslUnknown_00439950 *entry = group;
        if (group)
            entry = group->FUN_00439AD0(name);

        FeslUnknown_0043C3A0 record(static_cast<const FeslUnknown_0043C3A0 &>(*entry));
        if (!record.unk74 && FUN_00436F30())
        {
            ++record.unk64;
            GetAchievementManager()->FUN_0043D000(record);
        }
        AchievementRecordReader iterator(input);
        AchievementRecord achievement;
        if (iterator.FUN_004263A0(&achievement))
        {
            record.date = achievement.date;
            date = achievement.date;
            ServiceHubImpl *service = DAT_00C1D9E4;
            static_cast<AchievementManagerImpl *>(service->GetManager0())->FUN_0043D000(record);
        }
        FUN_0041E7B0('ACHI', 'EVNG', 0);
        AchievementManagerImpl *object = GetAchievementManager();
        result = object->FUN_00437650(0);
        AchievementManagerImpl *notify = GetAchievementManager();
        notify->callbacks.FUN_00437E20(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                       reinterpret_cast<int>(this), result);
    }
    else
    {
        if (input->GetStatus() == 0x4a4c)
        {
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->FUN_00437650(-710);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.FUN_00437E20(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                           reinterpret_cast<int>(this), result);
        }
        else
        {
            int error = status;
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->FUN_00437650(error);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.FUN_00437E20(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                           reinterpret_cast<int>(this), result);
        }
    }
}

// Updates the removed achievement's count, then notifies listeners.
// FUNCTION: 0x0043E340
void FeslUnknown_00436F30::FUN_0043E340(TxnPacket *input, int)
{
    int result;
    int status = input->GetStatus();
    ExceptionListReader exceptions;
    exceptions.index = 0;
    exceptions.owner = input;
    char nameBuffer[32];
    while (!status && exceptions.FUN_004223B0(nameBuffer, sizeof(nameBuffer), &status))
    {
    }
    if (!status)
    {
        AchievementManagerImpl *manager = GetAchievementManager();
        FeslUnknown_0043C330 *group = manager->FUN_00439C00(key);
        const FeslUnknown_00439950 *entry = group;
        if (group)
            entry = group->FUN_00439AD0(name);

        FeslUnknown_0043C3A0 record(static_cast<const FeslUnknown_0043C3A0 &>(*entry));
        if (FUN_00436F30())
        {
            if (record.unk64 > 0)
                --record.unk64;
            GetAchievementManager()->FUN_0043D000(record);
        }
        FUN_0041E7B0('ACHI', 'EVNR', 0);
        AchievementManagerImpl *object = GetAchievementManager();
        result = object->FUN_00437650(0);
        AchievementManagerImpl *notify = GetAchievementManager();
        notify->callbacks.FUN_00437E20(AwardCallback(&AchievementManagerListener::OnAwardRemoved),
                                       reinterpret_cast<int>(this), result);
    }
    else
    {
        if (input->GetStatus() == 0x4a4d)
        {
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->FUN_00437650(-711);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.FUN_00437E20(AwardCallback(&AchievementManagerListener::OnAwardRemoved),
                                           reinterpret_cast<int>(this), result);
        }
        else
        {
            int error = status;
            AchievementManagerImpl *object = GetAchievementManager();
            result = object->FUN_00437650(error);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.FUN_00437E20(AwardCallback(&AchievementManagerListener::OnAwardRemoved),
                                           reinterpret_cast<int>(this), result);
        }
    }
}

// Grants the award: online by a request (offline-granted awards first through FUN_0043E0C0), offline through the
// definition; the listeners hear OnAwardGranted on failure.
// FUNCTION: 0x0043F2E0
void FeslUnknown_00436F30::vf30()
{
    FeslUnknown_0043C330 *group = GetAchievementManager()->FUN_00439C00(key);
    const FeslUnknown_00439950 *entry = group;
    if (group)
        entry = group->FUN_00439AD0(name);
    FeslUnknown_0043C3A0 definition(static_cast<const FeslUnknown_0043C3A0 &>(*entry));
    if (IsOnline())
    {
        if (FUN_00436F30() && definition.unk74)
        {
            int error = FUN_0043E0C0(&definition);
            if (error)
            {
                TransactorImpl *transactor = reinterpret_cast<TransactorImpl *>(
                    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
                transactor->FUN_00438420(GetAchievementManager()->FUN_00437650(error), this,
                                         &FeslUnknown_00436F30::FUN_0043E110, 0);
                return;
            }
        }
        unsigned char buffer[0x100];
        TxnPacket request(buffer, 0x100);
        const char *names = name;
        AchievementManagerImpl *manager = GetAchievementManager();
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
            ->FUN_0042BDF0(&request, &owner, &names, 1, manager->GetClient());
        reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
            ->FUN_00438470(&request, this, &FeslUnknown_00436F30::FUN_0043E110, 0, 10000);
    }
    else if (definition.unk74)
    {
        int error = FUN_0043E0C0(&definition);
        if (error || definition.unk5C == -1)
        {
            int result = GetAchievementManager()->FUN_00437650(error);
            AchievementManagerImpl *notify = GetAchievementManager();
            notify->callbacks.FUN_00437E20(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                           reinterpret_cast<int>(this), result);
            return;
        }
    }
    else
    {
        int result = GetAchievementManager()->FUN_00437650(-707);
        AchievementManagerImpl *notify = GetAchievementManager();
        notify->callbacks.FUN_00437E20(AwardCallback(&AchievementManagerListener::OnAwardGranted),
                                       reinterpret_cast<int>(this), result);
    }
}

// Removes the award (online only; the listeners hear OnAwardRemoved offline).
// FUNCTION: 0x0043F5A0
void FeslUnknown_00436F30::vf34()
{
    if (!IsOnline())
    {
        int result = GetAchievementManager()->FUN_00437650(-707);
        AchievementManagerImpl *notify = GetAchievementManager();
        notify->callbacks.FUN_00437E20(AwardCallback(&AchievementManagerListener::OnAwardRemoved),
                                       reinterpret_cast<int>(this), result);
        return;
    }
    if (!HasDate())
    {
        TransactorImpl *transactor =
            reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
        transactor->FUN_00438420(GetAchievementManager()->FUN_00437650(-717), this, &FeslUnknown_00436F30::FUN_0043E340,
                                 0);
        return;
    }
    unsigned char buffer[0x100];
    TxnPacket request(buffer, 0x100);
    const char *names = name;
    AchievementManagerImpl *manager = GetAchievementManager();
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->FUN_0042BE40(&request, &owner, &names, 1, manager->GetClient());
    reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
        ->FUN_00438470(&request, this, &FeslUnknown_00436F30::FUN_0043E340, 0, 10000);
}
// The definition record's implicit destructor: vf30 calls its out-of-line copy on its early returns.
// FUNCTION: 0x00439BC0 Fesl::FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0
} // namespace Fesl

// FUNCTION: 0x00438420 FUN_00438420
template void TransactorImpl::FUN_00438420<Fesl::FeslUnknown_00436F30>(
    int, Fesl::FeslUnknown_00436F30 *, void (Fesl::FeslUnknown_00436F30::*)(Fesl::TxnPacket *, int), unsigned);

// NONMATCHING: 8 bytes differ; the callback's receiver is stored after its four cleared words (exe: before)
// FUNCTION: 0x00438470 FUN_00438470
template void TransactorImpl::FUN_00438470<Fesl::FeslUnknown_00436F30>(
    Fesl::TxnPacket *, Fesl::FeslUnknown_00436F30 *, void (Fesl::FeslUnknown_00436F30::*)(Fesl::TxnPacket *, int),
    void *, unsigned);
