#pragma once
// sizeof 0x194 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include <stddef.h>

class LockerEntry
{
  public:
    ECBase::ECString name; // +0x0
    char pad_001C[0x134];  // +0x1C nothing proves a field here
    char id[56];           // +0x150
    int status;            // +0x188
    char rest[8];          // +0x18C
};
typedef char LockerEntry_off_name[offsetof(LockerEntry, name) == 0x0 ? 1 : -1];
typedef char LockerEntry_off_id[offsetof(LockerEntry, id) == 0x150 ? 1 : -1];
typedef char LockerEntry_off_status[offsetof(LockerEntry, status) == 0x188 ? 1 : -1];
typedef char LockerEntry_off_rest[offsetof(LockerEntry, rest) == 0x18C ? 1 : -1];
typedef char LockerEntry_size[sizeof(LockerEntry) == 0x194 ? 1 : -1];
