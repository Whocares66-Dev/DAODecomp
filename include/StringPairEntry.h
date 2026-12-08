#pragma once
// Drafted by tools/gen_headers.py for StringPairEntry: verify and fix; every
// line is from what matched files prove. sizeof 0x3C (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include <stddef.h>

class StringPairEntry
{
  public:
    StringPairEntry &operator=(const StringPairEntry &source); // 0x0069F7E0

    int kind;                // +0x0
    ECBase::ECString first;  // +0x4
    ECBase::ECString second; // +0x20
};
