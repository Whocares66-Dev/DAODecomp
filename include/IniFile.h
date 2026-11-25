#pragma once
// IniFile: an .ini file held in memory (CClientOptions::SaveToDragonAgeIni 0x005E6280 / LoadFromDragonAgeIni 0x005E6600 keep one
// on the stack). No virtual functions. The constructor 0x0048A970 builds an ECString at +0 (0x004C0D90, its default
// constructor) and the ListWithDefault at +0x1C (0x0048A880, from a default-constructed ListDefault 0x00483920); Clear
// 0x004E2900 pops the list at +0x1C (its size read at +0x24, so the list's own head/size follow the 4-byte pad) and
// assigns the string "". The destructor 0x0048A9D0 is Clear plus the members' destructors.
// Size: not proven by an allocation (instances live on stacks); it ends where ListWithDefault ends, so no size assert.
#include "ECBase/ECString.h"
#include "ListWithDefault.h"

class IniFile {
public:
    IniFile();   // 0x0048A970, plain ret
    ~IniFile();  // 0x0048A9D0, plain ret: Clear(), then the members
    void Clear();  // 0x004E2900, plain ret

    ECBase::ECString path;     // +0x00: base name (Clear assigns L"" to it)
    ListWithDefault sections;  // +0x1C: the list Clear pops until its size (+0x24) is 0
};
