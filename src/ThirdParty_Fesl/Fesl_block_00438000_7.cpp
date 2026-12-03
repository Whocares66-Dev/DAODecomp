// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_004371B0.h"

// From src/ThirdParty_Fesl/0x004387A0_FUN_004387A0.cpp
// Removes nodes in a range and frees their associated entries.
// FUNCTION: 0x004387A0 eastl::list<Fesl::FeslUnknown_00437A50, eastl::allocator>::erase
template eastl::list<Fesl::FeslUnknown_00437A50>::iterator eastl::list<Fesl::FeslUnknown_00437A50>::erase(iterator,
                                                                                                          iterator);

// From src/ThirdParty_Fesl/0x0043A470_FUN_0043A470.cpp
// Selects an entry when the index is within the retrieved range.
// FUNCTION: 0x0043A470
void Fesl::FeslUnknown_004371B0::SetIndex(int value)
{
    AchievementManagerImpl *service = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    FeslUnknown_0043C330 *result = service->FindGroup(name);
    if (value >= 0 && value < static_cast<int>(result->entries.size()))
        index = value;
}
