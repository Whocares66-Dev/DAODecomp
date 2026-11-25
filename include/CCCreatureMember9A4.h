#pragma once
// Drafted by tools/gen_headers.py for CCCreatureMember9A4: verify and fix; every line is from what matched files prove.
// sizeof 0x48 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Resources.h"
#include <string>
#include <stddef.h>

class CCCreatureMember9A4 {
public:
    ~CCCreatureMember9A4();  // 0x006B0F10

    char pad_0000[0x28];  // +0x0 nothing proves a field here
    std::wstring name28;  // +0x28
    Resources res44;  // +0x44
};
typedef char CCCreatureMember9A4_off_name28[offsetof(CCCreatureMember9A4, name28) == 0x28 ? 1 : -1];
typedef char CCCreatureMember9A4_off_res44[offsetof(CCCreatureMember9A4, res44) == 0x44 ? 1 : -1];
typedef char CCCreatureMember9A4_size[sizeof(CCCreatureMember9A4) == 0x48 ? 1 : -1];
