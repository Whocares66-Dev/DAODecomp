// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/CriticalSection.h"
#include "DirtySDK/Net.h"

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;

namespace Fesl
{

} // namespace Fesl

// FUNCTION: 0x0041E850
Fesl::CriticalSection *FUN_0041E850()
{
    return &DAT_00BF1DD4;
}

namespace Fesl
{

} // namespace Fesl
