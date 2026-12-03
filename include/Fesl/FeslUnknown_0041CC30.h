#pragma once
// Provisional base class for the FESL virtual interface with vftable 0x00AE1944
// (1 slot, no RTTI):
//   slot 0: 0x0041CC30 (scalar deleting destructor)
//   non-deleting destructor: 0x0041E4A0 (mov dword ptr [ecx], 0xAE1944; ret)
// Size 4 bytes (vptr only); inherited by 0x0041E4B0, 0x00429AF0, 0x00443210,
// etc.
#include <stddef.h>

namespace Fesl
{

class FeslUnknown_0041CC30
{
  public:
    // Inline everywhere but the units that define FESL_OUT_OF_LINE_0041CC30 (0x0041E4A0 is called, not expanded,
    // by FeslUnknown_00442710's destructor).
#ifdef FESL_OUT_OF_LINE_0041CC30 // HACK(0x0041CC30): per-unit out-of-line shape (dev/hack-matches.tsv)
    virtual ~FeslUnknown_0041CC30();
#else
    virtual ~FeslUnknown_0041CC30() {}
#endif // 0x0041E4A0 (slot 0: 0x0041CC30 scalar
                                     // deleting destructor)
};

typedef char Fesl__FeslUnknown_0041CC30_size[sizeof(FeslUnknown_0041CC30) == 4 ? 1 : -1];

} // namespace Fesl
