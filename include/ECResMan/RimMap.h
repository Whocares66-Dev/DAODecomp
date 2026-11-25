#pragma once
#include <stddef.h>

namespace ECResMan {

// The five dwords RimMap's constructor takes by value (ret 0x14) and stores at +0x44..+0x58 (0x004C7845..0x004C7859).
// The caller 0x004C792E..0x004C793E builds them from the stack in ResMan's constructor; what they mean is not read.
struct RimParams {
    unsigned int a, b, c, d, e;
};

// The rim name -> RimEntry map of the resource manager (ResMan+0x90, `stdext::hash_map<std::wstring, RimEntry>` per the library).
// sizeof 0x58: ResMan's constructor 0x004C7880 constructs it at this+0x90 (0x004C792E) and the next member, a Mutex, at this+0xE8
// (0x004C7941). No vftable (no RTTI), no allocation of its own.
// Constructor 0x004C77F0: hash_map constructor 0x004C7000 on +0 (0x004C7824), std::wstring constructor 0x004C0D90 on +0x28
// (0x004C7834), then the five arguments to +0x44..+0x54.
class RimMap {
public:
    RimMap(RimParams params);  // 0x004C77F0

    char map[0x28];  // +0x00: hash_map<std::wstring,?>, constructor 0x004C7000 (0x004C7824); typeMap at ResMan+0x14 is the same type
    char name28[0x1C];  // +0x28: std::wstring, constructor 0x004C0D90 (0x004C7834); ends at 0x44
    RimParams params;  // +0x44
};
}
typedef char RimMap_size[sizeof(ECResMan::RimMap) == 0x58 ? 1 : -1];
typedef char RimMap_off[offsetof(ECResMan::RimMap, params) == 0x44 ? 1 : -1];
