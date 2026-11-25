#pragma once
// Drafted by tools/gen_headers.py for NamedHashMap: verify and fix; every line is from what matched files prove.
// sizeof 0x48 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class NamedHashMap {
public:
    void ClearAndDeleteValues();  // 0x00687F20
    NamedHashMap(void* source);  // 0x0068A5B0

    char pad_0000[0x48];  // +0x0 to the end, nothing proves a field
};
typedef char NamedHashMap_size[sizeof(NamedHashMap) == 0x48 ? 1 : -1];
