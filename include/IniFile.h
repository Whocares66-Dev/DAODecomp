#pragma once
// IniFile: an .ini file held in memory (CClientOptions::SaveToDragonAgeIni 0x005E6280 / LoadFromDragonAgeIni 0x005E6600 keep one
// on the stack). No virtual functions. The constructor 0x0048A970 builds an ECString at +0 (0x004C0D90, its default
// constructor) and the ListWithDefault at +0x1C (0x0048A880, from a default-constructed ListDefault 0x00483920); Clear
// 0x004E2900 pops the list at +0x1C (its size read at +0x24, so the list's own head/size follow the 4-byte pad) and
// assigns the string "". The destructor 0x0048A9D0 is Clear plus the members' destructors.
// The +0x1C member is a ListWithDefault (ctor 0x0048A880 taking a 0x44-byte ListDefault by value: `ret 0x44`; dtor 0x0048A900):
// a list (+4 head, +8 size) followed by that 0x44-byte default, 0x50 bytes in all. include/ListWithDefault.h is not used: it
// defines its own std::wstring, which cannot be included next to the real <string>. Size 0x6C follows from that; no
// allocation proves it (instances live on stacks), so no size assert.
#include "ECBase/ECString.h"

class IniFile {
public:
    IniFile();   // 0x0048A970, plain ret
    ~IniFile();  // 0x0048A9D0, plain ret: Clear(), then the members
    void Clear();  // 0x004E2900, plain ret

    ECBase::ECString path;     // +0x00: base name (Clear assigns L"" to it)
    char sections[0x50];       // +0x1C: ListWithDefault; Clear pops its list until the size at +0x24 is 0
};
