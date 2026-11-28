#pragma once
// Drafted by tools/gen_headers.py for HashMapUIntToString: verify and fix;
// every line is from what matched files prove. sizeof 0x1 (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include <string>
#include <stddef.h>

class HashMapUIntToString
{
  public:
    unsigned char TryInsert(unsigned int *key,
                            const std::wstring &text); // 0x00412E20

    char pad_0000[0x1]; // +0x0 to the end, nothing proves a field
};
typedef char HashMapUIntToString_size[sizeof(HashMapUIntToString) == 0x1 ? 1 : -1];
