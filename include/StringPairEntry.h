#pragma once
// Drafted by tools/gen_headers.py for StringPairEntry: verify and fix; every
// line is from what matched files prove. sizeof 0x3C (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include <string>
#include <stddef.h>

class StringPairEntry {
public:
  StringPairEntry &operator=(const StringPairEntry &source); // 0x0069F7E0

  int kind;            // +0x0
  std::wstring first;  // +0x4
  std::wstring second; // +0x20
};
typedef char
    StringPairEntry_off_kind[offsetof(StringPairEntry, kind) == 0x0 ? 1 : -1];
typedef char
    StringPairEntry_off_first[offsetof(StringPairEntry, first) == 0x4 ? 1 : -1];
typedef char
    StringPairEntry_off_second[offsetof(StringPairEntry, second) == 0x20 ? 1
                                                                         : -1];
typedef char StringPairEntry_size[sizeof(StringPairEntry) == 0x3C ? 1 : -1];
