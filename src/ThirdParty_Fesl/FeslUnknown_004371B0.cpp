// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <Fesl/FeslUnknown_004371B0.h>
#include <EASTL/sort.h>
#include <Fesl/FeslUnknown_00429F00.h>
#include <Fesl/FeslUnknown_0042F830.h>
#include <Fesl/FeslUnknown_0041F960.h>
#include <Fesl/FeslUnknown_004223B0.h>
#include <Fesl/FeslUnknown_00437630.h>
#include <Fesl/AchievementManagerListener.h>
extern Fesl::FeslUnknown_0042F830 *DAT_00C1D9E4;
int FUN_0041E7B0(int type, int key, const char *text);
namespace Fesl
{
static __forceinline FeslUnknown_00429F00 *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<FeslUnknown_00429F00 *>(service->vf00()) : 0;
}
__forceinline FeslUnknown_004371B0::~FeslUnknown_004371B0()
{
    if (Transactions())
        Transactions()->FUN_0042E390(this);
}
__forceinline FeslUnknown_00439280::~FeslUnknown_00439280()
{
}
__forceinline FeslUnknown_00437190::~FeslUnknown_00437190()
{
}
} // namespace Fesl
typedef Fesl::FeslUnknown_004371B0 Award;
typedef eastl::list<Award>::iterator AwardIterator;
typedef bool(__cdecl *AwardOrder)(Award, Award);

// Sorts an award-list range using the supplied comparator.
// FUNCTION: 0x0043A770 eastl::insertion_sort
template void eastl::insertion_sort(AwardIterator, AwardIterator, AwardOrder);

namespace Fesl
{
static __forceinline FeslUnknown_00437630 *GetAchievementManager()
{
    return static_cast<FeslUnknown_00437630 *>(DAT_00C1D9E4->GetManager0());
}

static __forceinline void Notify(void (AchievementManagerListener::*callback)(FeslUnknown_004371B0 *, int),
                                 FeslUnknown_004371B0 *award, int result)
{
    FeslUnknown_00437630 *manager = GetAchievementManager();
    manager->callbacks.FUN_00437E20(callback, award, result);
}

// Applies a pending achievement response and notifies listeners.
// FUNCTION: 0x0043E500
void FeslUnknown_004371B0::FUN_0043E500(FeslUnknown_0041F960 *input, int)
{
    int status = input->GetStatus();
    FeslUnknown_004223B0 stream;
    stream.index = 0;
    stream.owner = input;
    char buffer[32];
    while (!status && stream.FUN_004223B0(buffer, sizeof(buffer), &status))
    {
    }

    if (!status)
    {
        ++index;
        if (FUN_004371B0())
        {
            FeslUnknown_00437630 *manager = GetAchievementManager();
            FeslUnknown_0043C330 *group = manager->FUN_00439C00(name);
            if (group)
            {
                FeslUnknown_0043C3A0 *entry = group->FUN_00437BF0(index);
                if (entry)
                {
                    FeslUnknown_0043C3A0 updated(*entry);
                    updated.unk64 = 1;
                    GetAchievementManager()->FUN_0043D000(updated);
                }
            }
        }
        FUN_0041E7B0('ACHI', 'EVNP', 0);
        FeslUnknown_00437630 *manager = GetAchievementManager();
        int result = manager->FUN_00437650(0);
        Notify(&AchievementManagerListener::vf04, this, result);
    }
    else
    {
        int code = input->GetStatus();
        FeslUnknown_00437630 *manager = GetAchievementManager();
        int result = manager->FUN_00437650(code);
        Notify(&AchievementManagerListener::vf04, this, result);
    }
}

// Applies the response that clears a pending achievement and notifies listeners.
// FUNCTION: 0x0043E640
void FeslUnknown_004371B0::FUN_0043E640(FeslUnknown_0041F960 *input, int)
{
    int status = input->GetStatus();
    FeslUnknown_004223B0 stream;
    stream.index = 0;
    stream.owner = input;
    char buffer[32];
    while (!status && stream.FUN_004223B0(buffer, sizeof(buffer), &status))
    {
    }

    int result;
    if (!status)
    {
        if (FUN_004371B0())
        {
            FeslUnknown_00437630 *manager = GetAchievementManager();
            FeslUnknown_0043C330 *group = manager->FUN_00439C00(name);
            if (group)
            {
                FeslUnknown_0043C3A0 *entry = group->FUN_00437BF0(index);
                if (entry)
                {
                    FeslUnknown_0043C3A0 updated(*entry);
                    updated.unk64 = 0;
                    GetAchievementManager()->FUN_0043D000(updated);
                }
            }
        }
        FUN_0041E7B0('ACHI', 'EVND', 0);
        --index;
        FeslUnknown_00437630 *manager = GetAchievementManager();
        result = manager->FUN_00437650(0);
    }
    else
    {
        int code = input->GetStatus();
        FeslUnknown_00437630 *manager = GetAchievementManager();
        result = manager->FUN_00437650(code);
    }
    Notify(&AchievementManagerListener::vf08, this, result);
}
} // namespace Fesl
