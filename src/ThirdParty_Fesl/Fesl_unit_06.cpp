// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "ServiceHubImpl.h"

// Scalar deleting destructor of FeslUnknown_00439280 (vftable 0x00AE5674, base 0x00AE1A0C).
// FUNCTION: 0x00439280 Fesl::AwardHistoryList::`scalar deleting destructor'

// Destroys the nodes in a Fesl list and their nested date nodes.
// From src/ThirdParty_Fesl/0x0043A900_FUN_0043A900.cpp
// FUNCTION: 0x0043A900 eastl::ListBase<Fesl::AchievementAward, eastl::allocator>::DoClear
template void eastl::ListBase<Fesl::AchievementAward, eastl::allocator>::DoClear();
