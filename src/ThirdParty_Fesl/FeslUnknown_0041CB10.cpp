// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0041CB10.h"

static Fesl::NullLogger s_defaultNullLogger;
Fesl::NullLogger *PTR_DAT_00BF1DEC = &s_defaultNullLogger;

namespace Fesl
{

// FUNCTION: 0x0041CB10
void NullLogger::vf10(int, int, int, int, int, int, int, int)
{
}

// FUNCTION: 0x0041CB20
void NullLogger::vf18(int, const char *, const char *, const char *, const char *)
{
}

// FUNCTION: 0x0041CB30 Fesl::NullLogger::`scalar deleting destructor'
// FUNCTION: 0x00425C00
NullLogger *FUN_00425C00()
{
    return NullLogger::GetInstance();
}

// FUNCTION: 0x00AD5350 `Fesl::NullLogger::GetInstance'::`2'::`dynamic atexit destructor for 'fallback''

} // namespace Fesl
