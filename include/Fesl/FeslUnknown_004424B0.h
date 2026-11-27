#pragma once
// Provisional FESL key/identifier class (no RTTI; vftable 0x00AE5858 has 1
// slot: slot 0 = scalar deleting destructor 0x00442230 calling non-deleting
// destructor 0x004424E0; constructor 0x004424B0 initializes unk08 (+0x08) and
// unk10 (+0x10); 0x004424F0 compares (unk10, unk08) lexicographically as signed
// 64-bit integers). Size 0x18.
#include <stddef.h>

namespace Fesl {

class FeslUnknown_004424B0 {
public:
  FeslUnknown_004424B0(__int64 a, __int64 b); // 0x004424B0
  virtual ~FeslUnknown_004424B0(); // slot 0, 0x00442230 (scalar deleting; body
                                   // 0x004424E0)

  bool operator<(const FeslUnknown_004424B0 &other) const; // 0x004424F0

  // Implicit 4-byte alignment padding at +0x04 before 8-byte-aligned unk08.
  __int64 unk08; // +0x08
  __int64 unk10; // +0x10
};

typedef char Fesl__FeslUnknown_004424B0_off_unk08
    [offsetof(FeslUnknown_004424B0, unk08) == 0x08 ? 1 : -1];
typedef char Fesl__FeslUnknown_004424B0_off_unk10
    [offsetof(FeslUnknown_004424B0, unk10) == 0x10 ? 1 : -1];
typedef char
    Fesl__FeslUnknown_004424B0_size[sizeof(FeslUnknown_004424B0) == 0x18 ? 1
                                                                         : -1];

} // namespace Fesl
