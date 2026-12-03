// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_0043C3A0.h"
#include <EASTL/sort.h>
#include <EASTL/utility.h>

template <> void eastl::string::RangeInitialize(const char *pBegin, const char *pEnd);

typedef eastl::pair<eastl::string, Fesl::FeslUnknown_0043C3A0> RecordPair;

typedef eastl::list<Fesl::FeslUnknown_00436F30> AwardList;
template <>
template <>
void AwardList::DoInsert<AwardList::const_iterator>(eastl::ListNodeBase *, AwardList::const_iterator,
                                                    AwardList::const_iterator, eastl::false_type);
template <> AwardList &AwardList::operator=(const AwardList &);

namespace Fesl
{
static __forceinline FeslUnknown_00429F00 *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<FeslUnknown_00429F00 *>(service->vf00()) : 0;
}

__forceinline FeslUnknown_00436F30::~FeslUnknown_00436F30()
{
    if (Transactions())
        Transactions()->FUN_0042E390(this);
}
} // namespace Fesl

typedef bool(__cdecl *GroupOrder)(Fesl::FeslUnknown_00437050, Fesl::FeslUnknown_00437050);

// From src/ThirdParty_Fesl/0x0043CB30_FUN_0043CB30.cpp
// Initializes a string key and achievement entry from another pair.
// FUNCTION: 0x0043CB30 eastl::pair<eastl::basic_string<char, eastl::allocator>, Fesl::FeslUnknown_0043C3A0>::pair
template struct eastl::pair<eastl::string, Fesl::FeslUnknown_0043C3A0>;
static void ForcePairCopyCtor(RecordPair *dst, const RecordPair &src)
{
    new (dst) RecordPair(src);
}

// From src/ThirdParty_Fesl/0x0043EE20_FUN_0043EE20.cpp
// Insertion sorts linked records, copying each value and its nested list.
// FUNCTION: 0x0043EE20 eastl::insertion_sort<eastl::ListIterator<Fesl::FeslUnknown_00437050, ...>>
template void eastl::insertion_sort(eastl::list<Fesl::FeslUnknown_00437050>::iterator,
                                    eastl::list<Fesl::FeslUnknown_00437050>::iterator, GroupOrder);
