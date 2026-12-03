// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/CriticalSection.h"
#include "DirtySDK/Net.h"

extern Fesl::FeslUnknown_0041E860 DAT_00bf1dd4;

namespace Fesl
{

// FUNCTION: 0x0041E810
void CriticalSection::Enter()
{
    DirtySDK::NetCritEnter(crit);
}

// FUNCTION: 0x0041E820
bool CriticalSection::TryEnter()
{
    return DirtySDK::NetCritTry(crit) > 0;
}

// FUNCTION: 0x0041E840
void CriticalSection::Leave()
{
    DirtySDK::NetCritLeave(crit);
}

} // namespace Fesl

// FUNCTION: 0x0041E850
Fesl::CriticalSection *FUN_0041E850()
{
    return &DAT_00bf1dd4;
}

namespace Fesl
{

// FUNCTION: 0x00423D00 Fesl::CriticalSection::`scalar deleting destructor'
CriticalSection::~CriticalSection()
{
    DirtySDK::NetCritKill(crit);
    crit = 0;
}

} // namespace Fesl
