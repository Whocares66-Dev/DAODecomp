// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0041CB10.h"

extern Fesl::FeslUnknown_0041CB10 *PTR_DAT_00BF1DEC;

namespace Fesl
{

// FUNCTION: 0x0041CB10
void FeslUnknown_0041CB10::vf10(int, int, int, int, int, int, int, int)
{
}

// FUNCTION: 0x0041CB20
void FeslUnknown_0041CB10::vf18(int, int, int, int, int)
{
}

// FUNCTION: 0x0041CB30 Fesl::FeslUnknown_0041CB10::`scalar deleting destructor'
// FUNCTION: 0x00425C00
FeslUnknown_0041CB10 *FUN_00425C00()
{
    static FeslUnknown_0041CB10 fallback;
    return PTR_DAT_00BF1DEC;
}

// FUNCTION: 0x00AD5350 `Fesl::FUN_00425C00'::`2'::`dynamic atexit destructor for 'fallback''

} // namespace Fesl
