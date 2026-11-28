#pragma once
// Drafted by tools/gen_headers.py for StringList: verify and fix; every line is
// from what matched files prove. sizeof 0x10 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <string>
#include <stddef.h>

class StringList
{
  public:
    bool Contains(const std::wstring &str); // 0x004C5B30

    char items[16]; // +0x0
};
typedef char StringList_off_items[offsetof(StringList, items) == 0x0 ? 1 : -1];
typedef char StringList_size[sizeof(StringList) == 0x10 ? 1 : -1];
