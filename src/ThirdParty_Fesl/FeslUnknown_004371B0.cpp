// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <Fesl/FeslUnknown_004371B0.h>
#include <EASTL/sort.h>
#include <Fesl/FeslUnknown_00429F00.h>
#include <Fesl/FeslUnknown_0042F830.h>
extern Fesl::FeslUnknown_0042F830 *DAT_00C1D9E4;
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
