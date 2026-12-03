// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ListenerList.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

struct FeslObject
{
    int Init(int a, int b, int c, int d, int e);
};
void FUN_0042E130();

// Forwards five arguments to the lazily initialized Fesl object.
// From src/ThirdParty_Fesl/0x0042ECA0_FUN_0042ECA0.cpp
// FUNCTION: 0x0042ECA0
int FUN_0042ECA0(int a, int b, int c, int d, int e)
{
    if (reinterpret_cast<FeslObject *>(DAT_00C1DA08) == 0)
    {
        FUN_0042E130();
    }
    FeslObject *object = reinterpret_cast<FeslObject *>(DAT_00C1DA08);
    object->Init(a, b, c, d, e);
    return (int)object;
}

template <> void eastl::ListBase<Fesl::FeslUnknown_004371B0, eastl::allocator>::DoClear();
extern template void Fesl::ListenerList::Notify1<Fesl::AchievementManagerListener>(
    void (Fesl::AchievementManagerListener::*)(int), int);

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
            reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00())
                ->FUN_00433700(&request, this, &AchievementManagerImpl::FUN_0043AF50, 0, 10000);
            return;
        }
    } while (false);
    AchievementManagerImpl *e = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    callbacks.Notify1(&AchievementManagerListener::vf24, e->TranslateError(-707));
}
