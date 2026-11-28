// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0041E810.h"
#include "DirtySDK/Net.h"

extern Fesl::FeslUnknown_0041E860 DAT_00bf1dd4;

namespace Fesl
{

// FUNCTION: 0x0041E810
void FeslUnknown_0041E810::Enter()
{
    DirtySDK::NetCritEnter(crit);
}

// FUNCTION: 0x0041E820
bool FeslUnknown_0041E810::TryEnter()
{
    return DirtySDK::NetCritTry(crit) > 0;
}

// FUNCTION: 0x0041E840
void FeslUnknown_0041E810::Leave()
{
    DirtySDK::NetCritLeave(crit);
}

} // namespace Fesl

// FUNCTION: 0x0041E850
Fesl::FeslUnknown_0041E810 *FUN_0041E850()
{
    return &DAT_00bf1dd4;
}

namespace Fesl
{

// FUNCTION: 0x00423D00 Fesl::FeslUnknown_0041E810::`scalar deleting destructor'
FeslUnknown_0041E810::~FeslUnknown_0041E810()
{
    DirtySDK::NetCritKill(crit);
    crit = 0;
}

} // namespace Fesl
