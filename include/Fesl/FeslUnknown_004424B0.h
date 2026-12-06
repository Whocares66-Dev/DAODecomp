#pragma once
// Provisional FESL key/identifier class (no RTTI; vftable 0x00AE5858 has 1
// slot: slot 0 = scalar deleting destructor 0x00442230 calling non-deleting
// destructor 0x004424E0; constructor 0x004424B0 initializes lowKey (+0x08) and
// highKey (+0x10); 0x004424F0 compares (highKey, lowKey) lexicographically as
// signed 64-bit integers). Size 0x18.
#include <stddef.h>

namespace Fesl
{

class UserKey
{
  public:
    UserKey(__int64 a, __int64 b);              // 0x004424B0
    virtual ~UserKey();                         // 0x004424E0 (scalar deleting 0x00442230)
    bool operator<(const UserKey &other) const; // 0x004424F0

    // Implicit 4-byte alignment padding at +0x04 before 8-byte-aligned lowKey.
    __int64 lowKey;  // +0x08
    __int64 highKey; // +0x10
};

typedef char Fesl__FeslUnknown_004424B0_off_lowKey[offsetof(UserKey, lowKey) == 0x08 ? 1 : -1];
typedef char Fesl__FeslUnknown_004424B0_off_highKey[offsetof(UserKey, highKey) == 0x10 ? 1 : -1];
typedef char Fesl__FeslUnknown_004424B0_size[sizeof(UserKey) == 0x18 ? 1 : -1];

} // namespace Fesl
