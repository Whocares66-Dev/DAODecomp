// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/ExceptionListReader.h"
#include "ServiceHubImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include <string.h>

int FUN_0041E7B0(int type, int key, const char *text);

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::DoDestroyValues(AttributeVector::pointer, AttributeVector::pointer);

namespace Fesl
{
__forceinline FeslUnknown_0043C3A0::~FeslUnknown_0043C3A0()
{
}

__forceinline FeslUnknown_00439950::~FeslUnknown_00439950()
{
}

static __forceinline AchievementManagerImpl *GetAchievementManager()
{
    return static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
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
} // namespace Fesl
