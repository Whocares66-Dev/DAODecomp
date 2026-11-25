#pragma once
// Drafted by tools/gen_headers.py for MinimizedAbilityHeaderList: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class AbilityHeader;

class MinimizedAbilityHeaderList {
public:
    int IndexOf(AbilityHeader* entry);  // 0x006AE450
    void Remove(const void* value);  // 0x006AFF00

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
typedef char MinimizedAbilityHeaderList_size[sizeof(MinimizedAbilityHeaderList) == 0x1 ? 1 : -1];
